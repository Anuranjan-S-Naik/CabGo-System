# Cab Booking System - C Backend

This is the backend implementation of the Cab Booking System using custom data structures in C.

## Data Structures Implemented

1. **Min-Heap** - Efficient nearest cab finding (O(log n) insertion/extraction)
2. **Hash Table** - Fast cab and user lookups with chaining for collision resolution
3. **Graph** - City map representation using adjacency lists (grid-based)
4. **Dijkstra's Algorithm** - Shortest path calculation for routes
5. **Priority Queue** - Booking request management by priority
6. **Linked List** - Ride history tracking (doubly linked)
7. **Queue** - Waiting passenger management (circular queue)

## Project Structure

```
backend/
├── include/          # Header files
│   ├── min_heap.h
│   ├── hash_table.h
│   ├── graph.h
│   ├── dijkstra.h
│   ├── priority_queue.h
│   ├── linked_list.h
│   ├── queue.h
│   └── cab_service.h
├── src/              # Implementation files
│   ├── min_heap.c
│   ├── hash_table.c
│   ├── graph.c
│   ├── dijkstra.c
│   ├── priority_queue.c
│   ├── linked_list.c
│   ├── queue.c
│   ├── cab_service.c
│   └── main.c
├── Makefile          # Build system
└── README.md         # This file
```

## Building and Running

### Prerequisites
- GCC compiler (MinGW for Windows)
- Make utility

### Build Commands

```bash
# Build the project
make

# Run the program
make run

# Clean build artifacts
make clean
```

## Features

- Interactive menu-driven interface
- Sample data (users and cabs) pre-loaded
- Find nearest available cabs
- Book cabs with automatic route calculation
- View ride history
- System status monitoring
- 20x20 grid-based city map

## Sample Usage

1. **View Available Cabs** - See all cabs ready for booking
2. **Find Nearest Cabs** - Enter a location to find closest cabs
3. **Book a Cab** - Complete booking with route and fare calculation
4. **View History** - See past rides for any user
5. **Complete Ride** - Mark a ride as complete and free up the cab

## Technical Details

- **Grid Size**: 20x20 (400 nodes in the city graph)
- **Fare Rate**: $2.50 per distance unit
- **Default Users**: Alice, Bob, Charlie
- **Default Cabs**: 8 cabs distributed across the city
