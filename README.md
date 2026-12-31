# Clinic Appointment Program (CCP4213 — Group 8)

A C++ console-based clinic appointment management system with linked lists, searching, sorting, hashing, and stack/queue operations. Runs natively in the terminal **or** in the browser as WebAssembly in an xterm.js shell.

**Live site:** https://tiny-showcase-soo.github.io/ccp4213_group8_assignment/

## Compile

```sh
g++ Group8.cpp -o Group8
```

## Run on the Web

The program is compiled to WebAssembly (Emscripten) and runs in an xterm.js terminal in the browser. It is deployed automatically to GitHub Pages by `.github/workflows/deploy.yml` on every push to `main`.

Live site: https://tiny-showcase-soo.github.io/ccp4213_group8_assignment/

**Demo accounts:** `demo` / `demo123` (patient) and `admin` / `admin123` (admin)

> Note: in the browser, data is stored in-memory only and resets when the page reloads.

### Local web build (requires Docker)

```sh
mkdir -p site
docker run --rm -v "$PWD":/src -u "$(id -u):$(id -g)" emscripten/emsdk:7.0.5 \
  em++ /src/Group8.cpp -O2 \
    -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 \
    -sFORCE_FILESYSTEM -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=1 \
    -sENVIRONMENT=web \
    --js-library /src/web/vendor/emscripten-pty.js \
    --preload-file /src/data/users.txt@/users.txt \
    --preload-file /src/data/appointments.txt@/appointments.txt \
    -o /src/site/Group8.mjs
cp web/index.html web/app.js web/style.css site/
mkdir -p site/vendor
cp web/vendor/xterm-pty.mjs web/vendor/xterm-pty.LICENSE.txt site/vendor/
python3 -m http.server 8931 --directory site   # open http://localhost:8931
```

### Deployment

Push to `main`. One-time setup: repository **Settings → Pages → Source: GitHub Actions**.

## Files

| Path | Purpose |
| --- | --- |
| `Group8.cpp` | Main program |
| `data/appointments.txt`, `data/users.txt` | Seed data (web build) |
| `main_data` → `appointments.txt`, `temp_data` → `temp.txt` | Runtime data files |
| `web/` | Web shell (`index.html`, `app.js`, `style.css`, vendored xterm-pty) |
| `Group8_CCP4213_Assignment_Report.pdf` | Assignment report |

## Requirements Checklist

### 1. Objects
- At least one struct
- At least one class

### 2. Algorithms
- Stack or Queue array implementation
- Linked List
- Searching
- Sorting
- Hashing

### 3. Processes
- Add
- Edit
- Delete
- Display
- Search

### 4. Other
- Comments
- Good indentation
- Professional-looking output
- User-friendly interface
- Accurate logic
