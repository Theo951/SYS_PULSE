# SysPulse 🖥️

> Real-time system monitoring dashboard — C kernel layer, Python backend, live web UI.

![Python](https://img.shields.io/badge/Python-3.11-3776AB?style=flat&logo=python&logoColor=white)
![C](https://img.shields.io/badge/C-native_metrics-A8B9CC?style=flat&logo=c&logoColor=white)
![FastAPI](https://img.shields.io/badge/FastAPI-0.100+-009688?style=flat&logo=fastapi&logoColor=white)
![WebSocket](https://img.shields.io/badge/WebSocket-real--time-4A90D9?style=flat)
![SQLite](https://img.shields.io/badge/SQLite-historical_data-003B57?style=flat&logo=sqlite&logoColor=white)
![Docker](https://img.shields.io/badge/Docker-containerized-2496ED?style=flat&logo=docker&logoColor=white)

---

## Overview

SysPulse is a full-stack system monitoring tool that reads CPU, memory, and process metrics directly from the OS kernel via a native **C library**, exposes them through a **FastAPI** backend with REST and WebSocket endpoints, and displays them on a real-time **HUD-style dashboard**.

The project intentionally spans multiple layers of the stack — from low-level kernel APIs to a live web interface — to demonstrate end-to-end software engineering skills.

---

## Architecture

```
┌─────────────────────────────────────────────┐
│              Browser (port 8000)            │
│         HUD Dashboard  ·  Chart.js          │
│              WebSocket client               │
└────────────────────┬────────────────────────┘
                     │ ws://
┌────────────────────▼────────────────────────┐
│           FastAPI Backend (Python)          │
│  REST /metrics  ·  WS /ws  ·  GET /history │
│         SQLite — historical storage         │
└────────────────────┬────────────────────────┘
                     │ ctypes FFI
┌────────────────────▼────────────────────────┐
│        Native Collector (C library)         │
│  macOS: mach/sysctl  ·  Linux: /proc        │
│   CPU · RAM · Process count                 │
└─────────────────────────────────────────────┘
```

---

## Tech Stack

| Layer | Technology | Purpose |
|---|---|---|
| Kernel interface | C + mach/sysctl | Read raw OS metrics |
| FFI bridge | Python `ctypes` | Call C library from Python |
| Backend | FastAPI + Uvicorn | REST API + WebSocket server |
| Database | SQLite | Persist historical metrics |
| Frontend | HTML + JS + Chart.js | Real-time dashboard |
| DevOps | Docker + Compose | Containerization |

---

## Features

- **Real-time metrics** streamed via WebSocket every second
- **CPU breakdown** — user, system, idle percentages
- **Memory usage** — used/available/total in MB
- **Process count** — live active processes
- **Historical data** — last 24h stored in SQLite, queryable via REST
- **Auto-reconnect** — WebSocket client reconnects on disconnect
- **HUD dashboard** — animated gauges, live chart, event log
- **Cross-platform** — macOS (mach API) and Linux (/proc) support
- **Dockerized** — single `docker compose up` to run

---

## Project Structure

```
syspulse/
├── collector/
│   ├── metrics.c          # OS metrics via native APIs
│   ├── metrics.h          # Struct definitions
│   └── Makefile           # Builds libmetrics.dylib / .so
├── backend/
│   ├── main.py            # FastAPI app — REST + WebSocket
│   ├── collector.py       # ctypes bridge to C library
│   ├── database.py        # SQLite — save & query history
│   └── requirements.txt
├── frontend/
│   └── index.html         # Single-file dashboard
├── Dockerfile
├── docker-compose.yml
└── README.md
```

---

## Getting Started

### Prerequisites

- macOS or Linux
- Python 3.10+
- GCC
- (Optional) Docker Desktop

### 1. Build the C collector

```bash
cd collector
make
```

### 2. Install Python dependencies

```bash
cd ../backend
pip install -r requirements.txt
```

### 3. Start the server

```bash
uvicorn main:app --reload --port 8000
```

### 4. Open the dashboard

Navigate to `http://localhost:8000` in your browser.

---

### Docker (alternative)

```bash
docker compose up --build
```

---

## API Reference

| Method | Endpoint | Description |
|---|---|---|
| GET | `/metrics` | Current snapshot — CPU, RAM, processes |
| GET | `/health` | Health check |
| GET | `/history?limit=120` | Last N records from SQLite |
| WS | `/ws` | Real-time stream — 1 update/second |
| GET | `/docs` | Interactive Swagger UI |

### Example response — `GET /metrics`

```json
{
  "cpu": {
    "usage_percent": 12.3,
    "user": 8.1,
    "system": 4.2,
    "idle": 87.7
  },
  "memory": {
    "usage_percent": 74.6,
    "used_mb": 6113.5,
    "total_mb": 8192.0,
    "available_mb": 2078.5
  },
  "processes": 631
}
```

---

## Technical Highlights

**C ↔ Python FFI via ctypes** — The C library is compiled as a shared object (`.dylib` / `.so`) and loaded at runtime by Python. Struct layouts are mirrored precisely between the two languages to ensure correct memory interpretation across the FFI boundary.

**Dual-snapshot CPU measurement** — CPU usage is computed by reading tick counters twice with a 200ms interval and calculating the delta, matching the methodology used by tools like `top` and `htop`.

**WebSocket broadcast pattern** — The `ConnectionManager` class maintains a list of active WebSocket connections and broadcasts metric updates to all connected clients concurrently, with automatic cleanup of stale connections.

**Automatic data retention** — On startup, the backend purges records older than 24 hours from SQLite, keeping the database lean without manual intervention.

---

## What I Learned

- Interfacing C and Python at the binary level using `ctypes` and shared libraries
- Reading system metrics from kernel APIs (`mach_host_self`, `host_statistics64`, `sysctl`) on macOS
- Designing and implementing a WebSocket server with FastAPI for real-time data streaming
- Building a single-page frontend with Chart.js that responds to live server events
- Containerizing a multi-component Python + C application with Docker

---

## License

MIT