# CabGo - Cab Booking System

A comprehensive cab booking system demonstrating advanced data structures and algorithms implemented in C, with a modern web frontend.

## Project Overview

This project is an academic demonstration of how fundamental data structures power real-world applications. It features a fully functional cab booking system with:

- **Backend**: Custom data structures implemented from scratch in C
- **Frontend**: Modern, responsive web interface with interactive features
- **Architecture**: Demonstration mode (separate backend and independent web UI)

## Features

### Core Functionality
- 🔍 Find nearest available cabs using Min-Heap
- 🗺️ Calculate optimal routes using Dijkstra's Algorithm
- 💰 Estimate fares based on distance
- 📦 Book cabs with automatic assignment
- 📜 Track complete ride history
- 👨‍💼 Admin panel for cab management

### Data Structures Implemented (C)

1. **Min-Heap** - O(log n) cab selection by distance
2. **Hash Table** - O(1) average lookup for cabs and users
3. **Graph (Adjacency List)** - City map representation
4. **Dijkstra's Algorithm** - Shortest path calculation
5. **Priority Queue** - Booking request management
6. **Linked List** - Ride history tracking
7. **Queue** - Waiting passenger management

## Project Structure

```
DSA EL(Cab- Booking system)/
├── backend/                 # C implementation
│   ├── include/            # Header files (.h)
│   ├── src/                # Source files (.c)
│   ├── Makefile            # Build system
│   └── README.md           # Backend documentation
│
├── frontend/               # Web interface
│   ├── css/
│   │   └── styles.css     # Modern styling
│   ├── js/
│   │   ├── api.js         # Mock data layer
│   │   └── map.js         # Interactive map
│   ├── index.html         # Landing page
│   ├── login.html         # User login
│   ├── register.html      # User registration
│   ├── dashboard.html     # Main booking interface
│   ├── history.html       # Ride history
│   ├── admin.html         # Admin panel
│   └── README.md          # Frontend documentation
│
└── README.md              # This file
```

## Quick Start

### Backend (C Program)

```bash
cd backend
make
make run
```

This will:
1. Compile all C source files
2. Link them into executable
3. Run the interactive menu-driven program

### Frontend (Web Interface)

1. Open `frontend/index.html` in a web browser
2. Login with demo credentials:
   - Email: `alice@email.com`
   - Password: `pass123`
3. Start booking cabs!

**Note**: The frontend works independently with mock data. It simulates the C backend's data structures for demonstration purposes.

## System Specifications

- **Grid Size**: 20×20 (400 intersections)
- **Fare Rate**: $2.50 per distance unit
- **Default Cabs**: 8 cabs distributed across the city
- **Default Users**: 3 pre-registered users

## How It Works

### 1. Cab Finding (Min-Heap)
When you request a cab:
- All available cabs are inserted into a min-heap based on distance to pickup
- The nearest cab is extracted in O(log n) time
- Cab is assigned and marked as busy

### 2. Route Calculation (Dijkstra's Algorithm)
For every booking:
- Pickup and drop locations are converted to graph nodes
- Dijkstra's algorithm finds the shortest path
- Distance is calculated for fare estimation

### 3. Booking Management (Priority Queue)
Booking requests are prioritized:
- Premium users get higher priority (value 0)
- Regular users use standard priority (value 1)
- Requests are processed in priority order

### 4. Data Storage (Hash Table)
Quick lookups:
- Cab details by ID: O(1) average
- User authentication by email: O(n) worst case
- Collision handling via chaining

### 5. Ride History (Linked List)
Every completed ride:
- Appended to doubly linked list
- Maintains chronological order
- Easy traversal for user history

## Demo Workflow

1. **User logs in** → Hash table lookup
2. **Selects locations on map** → Graph node identification
3. **Finds nearest cabs** → Min-heap extraction
4. **Calculates route** → Dijkstra's algorithm
5. **Estimates fare** → Distance × rate
6. **Books cab** → Priority queue insertion
7. **Completes ride** → Linked list append

## Educational Value

This project demonstrates:
- Practical application of abstract data structures
- Time complexity optimization (O(log n) vs O(n))
- Space-time tradeoffs in algorithm design
- Real-world system architecture
- Integration of backend algorithms with frontend UX

## Technologies Used

### Backend
- **Language**: C
- **Compiler**: GCC (MinGW recommended for Windows)
- **Build System**: Make

### Frontend
- **HTML5**: Semantic structure
- **CSS3**: Modern styling with glassmorphism
- **JavaScript**: Vanilla ES6+
- **Canvas API**: Interactive map rendering

## Future Enhancements

- [ ] WebAssembly integration for running C backend in browser
- [ ] REST API server in C for true frontend-backend integration
- [ ] Real-time cab position updates
- [ ] Multiple route options (fastest vs shortest)
- [ ] Ride sharing and carpooling
- [ ] Peak hour surge pricing
- [ ] Driver ratings and reviews

## Contributors

This project was created as a Data Structures and Algorithms academic demonstration.

## License

Educational use only. Created for DSA project demonstration.

---

**Built with ❤️ using C and Modern Web Technologies**
