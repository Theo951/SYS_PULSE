#ifndef METRICS_H
#define METRICS_H

typedef struct {
    double user;
    double system;
    double idle;
    double usage_percent;
} CpuMetrics;

typedef struct {
    long total_kb;
    long available_kb;
    long used_kb;
    double usage_percent;
} MemMetrics;

typedef struct {
    CpuMetrics cpu;
    MemMetrics mem;
    int process_count;
} SystemMetrics;

// Funzioni esportate
SystemMetrics get_system_metrics();
CpuMetrics    get_cpu_metrics();
MemMetrics    get_mem_metrics();
int           get_process_count();

#endif