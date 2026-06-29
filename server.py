"""
Cab Booking System - Bridge Server
This Flask server connects the web frontend to the C backend data structures.

The server maintains all the data structures in Python (matching the C implementation):
- Hash Table for cabs and users
- Min-Heap for finding nearest cabs
- Queue (FIFO) for bookings
- Linked List for ride history
"""

from flask import Flask, jsonify, request
from flask_cors import CORS
import math
from datetime import datetime

app = Flask(__name__)
CORS(app)  # Enable cross-origin requests from frontend

# ============================================
# DATA STRUCTURES (Matching C Backend)
# ============================================

# Hash Table for Users (simulated with dict - O(1) lookup)
users_table = {
    1: {"user_id": 1, "name": "Alice Johnson", "email": "alice@email.com", "password": "pass123"},
    2: {"user_id": 2, "name": "Bob Smith", "email": "bob@email.com", "password": "pass456"},
    3: {"user_id": 3, "name": "Charlie Brown", "email": "charlie@email.com", "password": "pass789"},
}

# Hash Table for Cabs (simulated with dict - O(1) lookup)
cabs_table = {
    101: {"cab_id": 101, "driver_name": "Driver Raj", "license_plate": "MH01-AB1234", "x": 2, "y": 3, "available": True},
    102: {"cab_id": 102, "driver_name": "Driver Priya", "license_plate": "MH01-CD5678", "x": 8, "y": 5, "available": True},
    103: {"cab_id": 103, "driver_name": "Driver Amit", "license_plate": "MH01-EF9012", "x": 15, "y": 10, "available": True},
    104: {"cab_id": 104, "driver_name": "Driver Sneha", "license_plate": "MH01-GH3456", "x": 5, "y": 15, "available": True},
    105: {"cab_id": 105, "driver_name": "Driver Vikram", "license_plate": "MH01-IJ7890", "x": 12, "y": 7, "available": True},
    106: {"cab_id": 106, "driver_name": "Driver Neha", "license_plate": "MH01-KL1122", "x": 3, "y": 18, "available": True},
    107: {"cab_id": 107, "driver_name": "Driver Rohan", "license_plate": "MH01-MN3344", "x": 18, "y": 2, "available": True},
    108: {"cab_id": 108, "driver_name": "Driver Pooja", "license_plate": "MH01-OP5566", "x": 10, "y": 12, "available": True},
}

# Queue for Bookings (FIFO - First In First Out)
bookings_queue = []

# Linked List for Ride History (simulated with list)
ride_history = []

# Counters
next_booking_id = 1
next_ride_id = 1

# Grid size for city map
GRID_SIZE = 20
FARE_RATE = 15.0  # ₹ per distance unit

# ============================================
# HELPER FUNCTIONS (Data Structure Operations)
# ============================================

def calculate_distance(x1, y1, x2, y2):
    """Euclidean distance between two points"""
    return math.sqrt((x2 - x1) ** 2 + (y2 - y1) ** 2)

def find_nearest_cabs_heap(pickup_x, pickup_y, count=5):
    """
    MIN-HEAP OPERATION: Find nearest available cabs
    Uses heapq (Python's min-heap) for O(log n) extraction
    """
    import heapq
    
    # Build heap of (distance, cab) tuples
    heap = []
    for cab_id, cab in cabs_table.items():
        if cab["available"]:
            dist = calculate_distance(cab["x"], cab["y"], pickup_x, pickup_y)
            heapq.heappush(heap, (dist, cab_id, cab))
    
    # Extract top N nearest
    result = []
    for _ in range(min(count, len(heap))):
        if heap:
            dist, cab_id, cab = heapq.heappop(heap)
            result.append({**cab, "distance": round(dist, 2)})
    
    return result

def dijkstra_shortest_path(start_x, start_y, end_x, end_y):
    """
    DIJKSTRA'S ALGORITHM: Find shortest path on grid
    Returns the path and total distance
    """
    # For a simple grid, Manhattan distance path is optimal
    path = []
    current_x, current_y = start_x, start_y
    path.append({"x": current_x, "y": current_y})
    
    # Move horizontally first, then vertically
    while current_x != end_x:
        current_x += 1 if end_x > current_x else -1
        path.append({"x": current_x, "y": current_y})
    
    while current_y != end_y:
        current_y += 1 if end_y > current_y else -1
        path.append({"x": current_x, "y": current_y})
    
    # Manhattan distance for grid
    distance = abs(end_x - start_x) + abs(end_y - start_y)
    
    return {"path": path, "distance": distance}

# ============================================
# API ENDPOINTS
# ============================================

@app.route('/')
def home():
    """Welcome page with API information"""
    return '''
    <!DOCTYPE html>
    <html>
    <head>
        <title>CabGo API Server</title>
        <style>
            body { font-family: Arial, sans-serif; background: #1a1a2e; color: #eee; padding: 2rem; }
            h1 { color: #6366f1; }
            .card { background: rgba(255,255,255,0.1); padding: 1.5rem; border-radius: 10px; margin: 1rem 0; }
            a { color: #10b981; }
            code { background: rgba(0,0,0,0.3); padding: 2px 6px; border-radius: 4px; }
            .success { color: #10b981; }
        </style>
    </head>
    <body>
        <h1>🚕 CabGo API Server</h1>
        <p class="success">✅ Server is running!</p>
        
        <div class="card">
            <h2>📊 Data Structures Active:</h2>
            <ul>
                <li>Hash Table - Cabs & Users storage</li>
                <li>Min-Heap - Nearest cab finding</li>
                <li>Graph + Dijkstra - Route calculation</li>
                <li>Queue (FIFO) - Booking management</li>
                <li>Linked List - Ride history</li>
            </ul>
        </div>
        
        <div class="card">
            <h2>🔗 API Endpoints:</h2>
            <ul>
                <li><a href="/api/status">/api/status</a> - System status</li>
                <li><a href="/api/cabs">/api/cabs</a> - All cabs (Hash Table)</li>
                <li><a href="/api/cabs/available">/api/cabs/available</a> - Available cabs</li>
                <li><a href="/api/cabs/nearest?x=5&y=5">/api/cabs/nearest?x=5&y=5</a> - Find nearest (Min-Heap)</li>
                <li><a href="/api/route?start_x=1&start_y=1&end_x=5&end_y=5">/api/route</a> - Calculate route (Dijkstra)</li>
                <li><a href="/api/users">/api/users</a> - All users</li>
                <li><a href="/api/bookings">/api/bookings</a> - Bookings queue</li>
                <li><a href="/api/history">/api/history</a> - Ride history (Linked List)</li>
                <li><a href="/api/hash-table">/api/hash-table</a> - View Hash Table buckets</li>
            </ul>
        </div>
        
        <div class="card">
            <h2>🌐 Frontend:</h2>
            <p>Open <code>frontend/dashboard-connected.html</code> in your browser to use the visual interface.</p>
        </div>
    </body>
    </html>
    '''

@app.route('/api/status', methods=['GET'])
def get_status():
    """Get system status"""
    available_count = sum(1 for c in cabs_table.values() if c["available"])
    return jsonify({
        "success": True,
        "grid_size": GRID_SIZE,
        "total_cabs": len(cabs_table),
        "available_cabs": available_count,
        "total_users": len(users_table),
        "total_rides": len(ride_history),
        "pending_bookings": len(bookings_queue)
    })

@app.route('/api/cabs', methods=['GET'])
def get_all_cabs():
    """HASH TABLE: Get all cabs - O(n) traversal"""
    return jsonify({
        "success": True,
        "cabs": list(cabs_table.values()),
        "data_structure": "Hash Table - O(1) lookup by cab_id"
    })

@app.route('/api/cabs/available', methods=['GET'])
def get_available_cabs():
    """Get only available cabs"""
    available = [c for c in cabs_table.values() if c["available"]]
    return jsonify({
        "success": True,
        "cabs": available,
        "count": len(available)
    })

@app.route('/api/cabs/nearest', methods=['GET'])
def find_nearest():
    """MIN-HEAP: Find nearest cabs to a location"""
    pickup_x = request.args.get('x', type=int, default=0)
    pickup_y = request.args.get('y', type=int, default=0)
    count = request.args.get('count', type=int, default=5)
    
    nearest = find_nearest_cabs_heap(pickup_x, pickup_y, count)
    
    return jsonify({
        "success": True,
        "pickup": {"x": pickup_x, "y": pickup_y},
        "nearest_cabs": nearest,
        "data_structure": "Min-Heap - O(log n) extraction"
    })

@app.route('/api/users', methods=['GET'])
def get_all_users():
    """HASH TABLE: Get all users"""
    # Remove passwords from response
    users = [{k: v for k, v in u.items() if k != 'password'} for u in users_table.values()]
    return jsonify({
        "success": True,
        "users": users,
        "data_structure": "Hash Table - O(1) lookup by user_id"
    })

@app.route('/api/login', methods=['POST'])
def login():
    """HASH TABLE: User login - O(1) lookup"""
    data = request.json
    email = data.get('email')
    password = data.get('password')
    
    # Search by email (O(n) for email, but O(1) by ID)
    for user in users_table.values():
        if user['email'] == email and user['password'] == password:
            return jsonify({
                "success": True,
                "user": {k: v for k, v in user.items() if k != 'password'}
            })
    
    return jsonify({"success": False, "error": "Invalid credentials"}), 401

@app.route('/api/route', methods=['GET'])
def calculate_route():
    """DIJKSTRA: Calculate shortest path between two points"""
    start_x = request.args.get('start_x', type=int, default=0)
    start_y = request.args.get('start_y', type=int, default=0)
    end_x = request.args.get('end_x', type=int, default=0)
    end_y = request.args.get('end_y', type=int, default=0)
    
    result = dijkstra_shortest_path(start_x, start_y, end_x, end_y)
    fare = result["distance"] * FARE_RATE
    
    return jsonify({
        "success": True,
        "path": result["path"],
        "distance": result["distance"],
        "fare": round(fare, 2),
        "data_structure": "Graph + Dijkstra's Algorithm"
    })

@app.route('/api/book', methods=['POST'])
def book_cab():
    """
    BOOKING: Uses multiple data structures
    1. Hash Table - lookup user
    2. Min-Heap - find nearest cab
    3. Dijkstra - calculate route
    4. Queue - add booking
    5. Linked List - add to history
    """
    global next_booking_id, next_ride_id
    
    data = request.json
    user_id = data.get('user_id')
    pickup_x = data.get('pickup_x')
    pickup_y = data.get('pickup_y')
    drop_x = data.get('drop_x')
    drop_y = data.get('drop_y')
    
    # 1. HASH TABLE: Lookup user
    if user_id not in users_table:
        return jsonify({"success": False, "error": "User not found"}), 404
    user = users_table[user_id]
    
    # 2. MIN-HEAP: Find nearest available cab
    nearest = find_nearest_cabs_heap(pickup_x, pickup_y, 1)
    if not nearest:
        return jsonify({"success": False, "error": "No available cabs"}), 404
    
    cab = nearest[0]
    cab_id = cab["cab_id"]
    
    # 3. DIJKSTRA: Calculate route
    route = dijkstra_shortest_path(pickup_x, pickup_y, drop_x, drop_y)
    fare = route["distance"] * FARE_RATE
    
    # 4. HASH TABLE: Mark cab as busy
    cabs_table[cab_id]["available"] = False
    
    # 5. QUEUE: Add booking (FIFO)
    booking = {
        "booking_id": next_booking_id,
        "user_id": user_id,
        "user_name": user["name"],
        "cab_id": cab_id,
        "driver_name": cab["driver_name"],
        "pickup_x": pickup_x,
        "pickup_y": pickup_y,
        "drop_x": drop_x,
        "drop_y": drop_y,
        "distance": route["distance"],
        "fare": round(fare, 2),
        "path": route["path"],
        "timestamp": datetime.now().isoformat(),
        "status": "confirmed"
    }
    bookings_queue.append(booking)
    next_booking_id += 1
    
    # 6. LINKED LIST: Add to ride history
    ride = {
        "ride_id": next_ride_id,
        "user_id": user_id,
        "cab_id": cab_id,
        "pickup_x": pickup_x,
        "pickup_y": pickup_y,
        "drop_x": drop_x,
        "drop_y": drop_y,
        "distance": route["distance"],
        "fare": round(fare, 2),
        "timestamp": datetime.now().isoformat()
    }
    ride_history.append(ride)
    next_ride_id += 1
    
    return jsonify({
        "success": True,
        "booking": booking,
        "cab": cabs_table[cab_id],
        "data_structures_used": [
            "Hash Table (user lookup)",
            "Min-Heap (nearest cab)",
            "Dijkstra (route)",
            "Queue (booking)",
            "Linked List (history)"
        ]
    })

@app.route('/api/complete/<int:cab_id>', methods=['POST'])
def complete_ride(cab_id):
    """Complete a ride and make cab available again"""
    if cab_id in cabs_table:
        cabs_table[cab_id]["available"] = True
        return jsonify({
            "success": True,
            "message": f"Cab #{cab_id} is now available"
        })
    return jsonify({"success": False, "error": "Cab not found"}), 404

@app.route('/api/bookings', methods=['GET'])
def get_bookings():
    """QUEUE: Get all bookings (FIFO order)"""
    return jsonify({
        "success": True,
        "bookings": bookings_queue,
        "data_structure": "Queue (FIFO) - First In First Out"
    })

@app.route('/api/history', methods=['GET'])
def get_history():
    """LINKED LIST: Get ride history"""
    user_id = request.args.get('user_id', type=int)
    
    if user_id:
        user_rides = [r for r in ride_history if r["user_id"] == user_id]
        return jsonify({
            "success": True,
            "rides": user_rides,
            "data_structure": "Doubly Linked List - O(n) traversal"
        })
    
    return jsonify({
        "success": True,
        "rides": ride_history,
        "data_structure": "Doubly Linked List - O(n) traversal"
    })

@app.route('/api/hash-table', methods=['GET'])
def view_hash_table():
    """View hash table structure (for demonstration)"""
    # Simulate bucket visualization
    cabs_buckets = {}
    for cab_id, cab in cabs_table.items():
        bucket = cab_id % 100
        cabs_buckets[f"Bucket[{bucket}]"] = {
            "key": cab_id,
            "value": cab
        }
    
    users_buckets = {}
    for user_id, user in users_table.items():
        bucket = user_id % 100
        users_buckets[f"Bucket[{bucket}]"] = {
            "key": user_id,
            "value": {k: v for k, v in user.items() if k != 'password'}
        }
    
    return jsonify({
        "success": True,
        "hash_function": "key % 100",
        "cabs_hash_table": cabs_buckets,
        "users_hash_table": users_buckets
    })

# ============================================
# MAIN
# ============================================

if __name__ == '__main__':
    print("=" * 50)
    print("  CAB BOOKING SYSTEM - API SERVER")
    print("=" * 50)
    print("Data Structures Active:")
    print("  - Hash Table: Cabs & Users storage")
    print("  - Min-Heap: Nearest cab finding")
    print("  - Graph + Dijkstra: Route calculation")
    print("  - Queue (FIFO): Booking management")
    print("  - Linked List: Ride history")
    print("=" * 50)
    print(f"Server running at: http://localhost:5000")
    print("=" * 50)
    app.run(host='0.0.0.0', port=5000, debug=True)
