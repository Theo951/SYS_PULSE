#include "metrics.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <mach/mach.h>
#include <mach/processor_info.h>
#include <mach/mach_host.h>
#include <sys/sysctl.h>

/* ─── CPU ─────────────────────────────────────────────────────────────────── */

CpuMetrics get_cpu_metrics() {
    CpuMetrics m = {0};

    natural_t cpu_count = 0;
    processor_cpu_load_info_t load_a, load_b;
    mach_msg_type_number_t info_count;

    // Primo snapshot
    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO,
                        &cpu_count, (processor_info_array_t *)&load_a, &info_count);
    usleep(200000); // aspetta 200ms
    // Secondo snapshot
    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO,
                        &cpu_count, (processor_info_array_t *)&load_b, &info_count);

    long total_user = 0, total_system = 0, total_idle = 0, total = 0;

    for (natural_t i = 0; i < cpu_count; i++) {
        long du = load_b[i].cpu_ticks[CPU_STATE_USER]   - load_a[i].cpu_ticks[CPU_STATE_USER];
        long ds = load_b[i].cpu_ticks[CPU_STATE_SYSTEM] - load_a[i].cpu_ticks[CPU_STATE_SYSTEM];
        long di = load_b[i].cpu_ticks[CPU_STATE_IDLE]   - load_a[i].cpu_ticks[CPU_STATE_IDLE];
        long dt = du + ds + di;

        total_user   += du;
        total_system += ds;
        total_idle   += di;
        total        += dt;
    }

    if (total > 0) {
        m.user          = (double)total_user   / total * 100.0;
        m.system        = (double)total_system / total * 100.0;
        m.idle          = (double)total_idle   / total * 100.0;
        m.usage_percent = m.user + m.system;
    }

    vm_deallocate(mach_task_self(), (vm_address_t)load_a, info_count * sizeof(*load_a));
    vm_deallocate(mach_task_self(), (vm_address_t)load_b, info_count * sizeof(*load_b));

    return m;
}

/* ─── MEMORIA ─────────────────────────────────────────────────────────────── */

MemMetrics get_mem_metrics() {
    MemMetrics m = {0};

    // Memoria totale via sysctl
    int mib[2] = {CTL_HW, HW_MEMSIZE};
    uint64_t total_bytes = 0;
    size_t len = sizeof(total_bytes);
    sysctl(mib, 2, &total_bytes, &len, NULL, 0);
    m.total_kb = (long)(total_bytes / 1024);

    // Memoria usata via mach
    vm_size_t page_size;
    mach_port_t host = mach_host_self();
    host_page_size(host, &page_size);

    vm_statistics64_data_t vm_stat;
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&vm_stat, &count);

    long free_kb = (long)((vm_stat.free_count + vm_stat.inactive_count) * page_size / 1024);
    m.available_kb  = free_kb;
    m.used_kb       = m.total_kb - m.available_kb;
    m.usage_percent = (double)m.used_kb / m.total_kb * 100.0;

    return m;
}

/* ─── PROCESSI ────────────────────────────────────────────────────────────── */

int get_process_count() {
    int mib[3] = {CTL_KERN, KERN_PROC, KERN_PROC_ALL};
    size_t size = 0;
    sysctl(mib, 3, NULL, &size, NULL, 0);
    return (int)(size / sizeof(struct kinfo_proc));
}

/* ─── AGGREGATO ───────────────────────────────────────────────────────────── */

SystemMetrics get_system_metrics() {
    SystemMetrics s;
    s.cpu           = get_cpu_metrics();
    s.mem           = get_mem_metrics();
    s.process_count = get_process_count();
    return s;
}

/* ─── TEST MAIN ───────────────────────────────────────────────────────────── */

#ifdef TEST_MAIN
int main() {
    printf("Raccolta metriche (macOS)...\n");
    SystemMetrics s = get_system_metrics();
    printf("CPU usage:  %.1f%%\n", s.cpu.usage_percent);
    printf("RAM usage:  %.1f%% (%ld MB usati / %ld MB totali)\n",
           s.mem.usage_percent,
           s.mem.used_kb / 1024,
           s.mem.total_kb / 1024);
    printf("Processi:   %d\n", s.process_count);
    return 0;
}
#endif