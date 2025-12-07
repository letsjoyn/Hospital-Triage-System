# 🏥 ER Triage System

A professional hospital patient queue management system using a priority-based max heap data structure with a modern web interface.

## Overview

The ER Triage System is a real-time patient admission and treatment management platform designed for emergency rooms. It uses a **priority queue (max heap)** to sort patients by severity level and arrival order, ensuring critical patients are treated first.

### Key Features

- ✅ **Priority-Based Queuing** - Patients sorted by severity (1-10) and arrival time
- ✅ **Real-Time Updates** - Live queue refresh every 2 seconds
- ✅ **Professional Dashboard** - Modern, responsive UI built with Urbanist font
- ✅ **Statistics Tracking** - Monitor critical cases, average severity, total patients
- ✅ **Search & Filter** - Find patients quickly, filter by severity level
- ✅ **No External Dependencies** - Pure C++ backend using Windows sockets
- ✅ **CORS Enabled** - Works seamlessly with frontend

---

## System Requirements

- **OS**: Windows 10 or later
- **Compiler**: MinGW (g++) or Visual Studio C++
- **Browser**: Chrome, Firefox, Edge, or Safari (any modern browser)
- **Port**: 8080 (configurable)

---

## Installation & Setup

### Step 1: Download Files

Ensure you have these files in `d:\dsproject\`:

```
d:\dsproject\
├── ds.cpp              (Backend server)
├── index.html          (Frontend interface)
└── README.md           (This file)
```

### Step 2: Compile the Backend

Open PowerShell in `d:\dsproject\` and run:

**Using MinGW (g++):**
```bash
g++ -std=c++14 ds.cpp -o server -lws2_32 -lpthread
```

**Using Visual Studio:**
```bash
cl ds.cpp /link ws2_32.lib
```

Expected output:
```
Compiling... (should complete with no errors)
```

### Step 3: Start the Server

```bash
.\server.exe
```

Expected output:
```
Server started on http://localhost:8080
```

The server will now listen for incoming requests.

### Step 4: Open the Frontend

1. Open your web browser
2. Navigate to: `http://localhost:8080`
3. The dashboard should load automatically

---

## How to Use

### Adding a Patient

1. **Navigate to "Admit Patient" section** (left card on dashboard)
2. **Enter Patient Name** - Type the patient's full name
3. **Set Severity Level** - Use the slider (1-10):
   - **1-4**: Low priority (green)
   - **5-7**: High priority (orange)
   - **8-10**: Critical (red)
4. **Click "Add Patient"** - Patient joins the queue

### Treating a Patient

1. **Click "Treat Next Patient"** button (red button in Doctor's Station)
2. The system automatically selects the **highest priority patient**
3. Patient details appear in the Doctor's Station
4. Patient is removed from the queue

### Viewing the Queue

- **Current Queue Section** shows all waiting patients
- Patients are sorted by priority (highest severity first)
- Each card displays:
  - Patient name and position
  - Arrival order (tie-breaker)
  - Severity level badge

### Filtering & Searching

- **Search Box**: Type patient name to filter
- **Filter Tabs**: 
  - `All` - Show all patients
  - `Critical (8-10)` - High priority cases
  - `High (5-7)` - Medium priority
  - `Low (1-4)` - Low priority

### Dashboard Statistics

- **Total Patients** - Number of people waiting
- **Critical Cases** - Patients with severity 8-10
- **High Priority** - Patients with severity 5-7
- **Avg Severity** - Average severity level in queue

### Navigation Bar Stats

Real-time display of:
- Total waiting patients
- Number of critical cases
- Average severity level

---

## API Endpoints

The backend provides three REST endpoints:

### 1. Add Patient
**Request:**
```
GET /add?name=John%20Smith&severity=7
```

**Response:**
```json
{"status": "success"}
```

### 2. Treat Next Patient
**Request:**
```
GET /treat
```

**Response:**
```json
{"name": "John Smith", "severity": 7}
```

Or if queue is empty:
```json
null
```

### 3. Get All Patients
**Request:**
```
GET /list
```

**Response:**
```json
[
  {
    "name": "John Smith",
    "severity": 7,
    "arrivalOrder": 0
  },
  {
    "name": "Jane Doe",
    "severity": 9,
    "arrivalOrder": 1
  }
]
```

---

## Data Structure: Priority Queue (Max Heap)

The system uses a **max heap** to efficiently manage patient priority:

```
Priority = (Severity, -ArrivalOrder)

Patients with higher severity appear first.
If severity is equal, the patient who arrived first (lower arrivalOrder) is prioritized.
```

### Time Complexity

| Operation | Complexity |
|-----------|-----------|
| Add Patient | O(log n) |
| Treat Patient | O(log n) |
| Get All Patients | O(n) |

### Space Complexity
- O(n) where n = number of patients (max 100)

---

## Troubleshooting

### Issue: "Port 8080 already in use"

**Solution:** Change the port in `ds.cpp`:
```cpp
serverAddr.sin_port = htons(8081);  // Change 8080 to 8081
```

Then recompile:
```bash
g++ -std=c++14 ds.cpp -o server -lws2_32 -lpthread
```

### Issue: "Cannot connect to localhost:8080"

**Check if server is running:**
```bash
netstat -ano | findstr :8080
```

If not running, start the server:
```bash
.\server.exe
```

### Issue: Frontend not loading

1. Make sure `index.html` is in `d:\dsproject\`
2. Clear browser cache (Ctrl+Shift+Delete)
3. Try a different browser
4. Check browser console (F12 → Console) for errors

### Issue: CORS errors in browser console

The backend already includes CORS headers:
```cpp
"Access-Control-Allow-Origin: *\r\n"
```

If still seeing errors, try:
- Refreshing the page
- Clearing cache
- Using incognito mode

---

## Configuration

### Maximum Patients
In `ds.cpp`, line 8:
```cpp
const int MAX_PATIENTS = 100;  // Change this value
```

### Server Port
In `ds.cpp`, line 115:
```cpp
serverAddr.sin_port = htons(8080);  // Change to any port
```

### Queue Refresh Rate
In `index.html`, line 450:
```javascript
setInterval(updateQueue, 2000);  // Change 2000 to milliseconds
```

---

## Project Structure

```
ER Triage System/
│
├── Backend (C++)
│   ├── Priority Queue (Max Heap)
│   ├── Windows Socket Server
│   └── JSON Response Handler
│
└── Frontend (HTML/CSS/JavaScript)
    ├── Dashboard UI
    ├── Real-time Updates
    ├── Statistics Display
    └── Search & Filter
```

---

## Example Workflow

1. **Patient Arrives**
   ```
   Name: Alice Johnson
   Severity: 8 (Critical)
   Action: Click "Add Patient"
   ```

2. **Queue Status**
   ```
   Position 1: Alice Johnson (Severity 8)
   Position 2: Bob Smith (Severity 6)
   ```

3. **Doctor Treats**
   ```
   Click "Treat Next Patient"
   → Alice Johnson is selected (highest priority)
   → Alice removed from queue
   ```

4. **New Queue Status**
   ```
   Position 1: Bob Smith (Severity 6)
   ```

---

## Performance Notes

- ✅ Handles up to 100 patients efficiently
- ✅ O(log n) insertion and deletion
- ✅ Real-time updates every 2 seconds
- ✅ Minimal memory footprint (~1KB per patient)
- ✅ No database required

---

## Compiler Flags Explanation

```bash
g++ -std=c++14 ds.cpp -o server -lws2_32 -lpthread
```

| Flag | Meaning |
|------|---------|
| `-std=c++14` | Use C++14 standard |
| `ds.cpp` | Source file to compile |
| `-o server` | Output executable name |
| `-lws2_32` | Link Windows Socket library |
| `-lpthread` | Link threading library |

---

## Stopping the Server

Press `Ctrl+C` in the PowerShell terminal where the server is running.

```
Server started on http://localhost:8080
^C (Press this to stop)
```

---

## Future Enhancements

- [ ] Database persistence
- [ ] User authentication
- [ ] Patient medical history
- [ ] SMS notifications
- [ ] Multi-hospital support
- [ ] Advanced analytics dashboard

---

## License

This project is for educational purposes.

---

## Support

For issues or questions:
1. Check the **Troubleshooting** section
2. Verify all files are in correct location
3. Ensure port 8080 is available
4. Check browser console for errors (F12)

---

**Version**: 1.0  
**Last Updated**: December 2025  
**Author**: Hospital IT Department
