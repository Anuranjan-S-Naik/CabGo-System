// Mock Data Layer (Demonstration Mode)
// Simulates the C backend data structures for frontend demo

// Load saved data from localStorage or use defaults
function loadFromStorage(key, defaultValue) {
    const saved = localStorage.getItem(key);
    return saved ? JSON.parse(saved) : defaultValue;
}

function saveToStorage(key, value) {
    localStorage.setItem(key, JSON.stringify(value));
}

const mockData = {
    users: loadFromStorage('cabgo_users', [
        { user_id: 1, name: "Alice Johnson", email: "alice@email.com", phone: "1234567890", password: "pass123" },
        { user_id: 2, name: "Bob Smith", email: "bob@email.com", phone: "9876543210", password: "pass456" },
        { user_id: 3, name: "Charlie Brown", email: "charlie@email.com", phone: "5555555555", password: "pass789" }
    ]),

    cabs: loadFromStorage('cabs', [
        { cab_id: 101, driver_name: "Driver Raj", license_plate: "KA01-AB1234", latitude: 12.9716, longitude: 77.5946, available: true }, // Central Bangalore
        { cab_id: 102, driver_name: "Driver Priya", license_plate: "KA01-CD5678", latitude: 13.0358, longitude: 77.5970, available: true }, // Yelahanka
        { cab_id: 103, driver_name: "Driver Amit", license_plate: "KA01-EF9012", latitude: 12.9698, longitude: 77.7499, available: true }, // Whitefield
        { cab_id: 104, driver_name: "Driver Sneha", license_plate: "KA01-GH3456", latitude: 12.9279, longitude: 77.6271, available: true }, // Koramangala
        { cab_id: 105, driver_name: "Driver Vikram", license_plate: "KA01-IJ7890", latitude: 12.9791, longitude: 77.5912, available: true }, // MG Road
        { cab_id: 106, driver_name: "Driver Neha", license_plate: "KA01-KL1122", latitude: 13.0189, longitude: 77.5633, available: true }, // Hebbal
        { cab_id: 107, driver_name: "Driver Rohan", license_plate: "KA01-MN3344", latitude: 12.9352, longitude: 77.6245, available: true }, // Indiranagar
        { cab_id: 108, driver_name: "Driver Pooja", license_plate: "KA01-OP5566", latitude: 12.9121, longitude: 77.6446, available: true }  // HSR Layout
    ]),

    rides: loadFromStorage('rides', []),
    bookings: loadFromStorage('bookings', []),

    nextRideId: loadFromStorage('nextRideId', 1),
    nextBookingId: loadFromStorage('nextBookingId', 1),
    nextUserId: loadFromStorage('nextUserId', 4),
    gridSize: 20,
    fareRate: 15,  // ₹ per km

    // Calculate distance using Haversine formula (for lat/lng coordinates)
    calculateDistance(lat1, lng1, lat2, lng2) {
        const R = 6371; // Earth's radius in km
        const dLat = (lat2 - lat1) * Math.PI / 180;
        const dLng = (lng2 - lng1) * Math.PI / 180;
        const a = Math.sin(dLat / 2) * Math.sin(dLat / 2) +
            Math.cos(lat1 * Math.PI / 180) * Math.cos(lat2 * Math.PI / 180) *
            Math.sin(dLng / 2) * Math.sin(dLng / 2);
        const c = 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1 - a));
        return R * c; // Returns distance in km
    },

    // Find nearest cabs using Min-Heap concept
    findNearestCabs(pickupLat, pickupLng, limit = 5) {
        console.log("🔍 Searching all available cabs...");
        const availableCabs = this.cabs.filter(cab => cab.available);
        console.log("   📊 Found " + availableCabs.length + " available cabs");

        // Calculate distances for all cabs
        const cabsWithDistance = availableCabs.map(cab => ({
            ...cab,
            distance: this.calculateDistance(cab.latitude, cab.longitude, pickupLat, pickupLng)
        }));

        console.log("   🔢 Building min-heap with distances...");
        // Sort by distance (simulating min-heap extraction)
        cabsWithDistance.sort((a, b) => a.distance - b.distance);

        const result = cabsWithDistance.slice(0, limit);
        console.log("   ✅ Top " + result.length + " nearest cabs:", result.map(c =>
            "Cab #" + c.cab_id + " (" + c.distance.toFixed(2) + " km)"
        ));

        return result;
    },

    // Calculate simple straight-line path (for visualization)
    findShortestPath(startLat, startLng, endLat, endLng) {
        // For simplicity, just return straight line distance
        // In real app, you'd use routing API like OSRM or Mapbox Directions
        const path = [
            { lat: startLat, lng: startLng },
            { lat: endLat, lng: endLng }
        ];

        const distance = this.calculateDistance(startLat, startLng, endLat, endLng);

        return { path, distance };
    },

    // Estimate fare (simple calculation)
    estimateFare(distance) {
        return distance * this.fareRate;
    },

    // Book a cab
    bookCab(userId, pickupLat, pickupLng, dropLat, dropLng, priority = 1) {
        console.log("\n🚕 === BOOKING CAB - DATA STRUCTURES IN ACTION ===");
        console.log("📍 Pickup: (" + pickupLat.toFixed(4) + "," + pickupLng.toFixed(4) + "), Drop: (" + dropLat.toFixed(4) + "," + dropLng.toFixed(4) + ")");

        // 1. HASH TABLE LOOKUP - Find user
        console.log("\n1️⃣ HASH TABLE: Looking up user #" + userId);
        const user = this.users.find(u => u.user_id === userId);
        if (!user) {
            console.error("❌ User not found in hash table");
            return { success: false, message: "User not found" };
        }
        console.log("✅ Found user: " + user.name);

        // 2. MIN-HEAP - Find nearest cabs
        console.log("\n2️⃣ MIN-HEAP: Finding nearest available cabs...");
        const nearestCabs = this.findNearestCabs(pickupLat, pickupLng, 1);
        if (nearestCabs.length === 0) {
            console.error("❌ No available cabs (heap is empty)");
            return { success: false, message: "No available cabs" };
        }
        const cab = nearestCabs[0];
        console.log("✅ Extracted min from heap: Cab #" + cab.cab_id + " at distance " + cab.distance.toFixed(2) + " km");

        // 3. CALCULATE ROUTE - Calculate distance
        console.log("\n3️⃣ DISTANCE CALCULATION: Calculating route distance...");
        const pathResult = this.findShortestPath(pickupLat, pickupLng, dropLat, dropLng);
        console.log("✅ Route distance: " + pathResult.distance.toFixed(2) + " km");

        // 4. Calculate fare
        const fare = this.estimateFare(pathResult.distance);
        console.log("💰 Fare calculation: " + pathResult.distance + " × ₹" + this.fareRate + " = ₹" + fare.toFixed(2));

        // 4. QUEUE - Add booking (FIFO)
        console.log("\n4️⃣ QUEUE: Adding booking request (FIFO - First In, First Out)...");
        const booking = {
            booking_id: this.nextBookingId++,
            user_id: userId,
            cab_id: cab.cab_id,
            pickup_lat: pickupLat,
            pickup_lng: pickupLng,
            drop_lat: dropLat,
            drop_lng: dropLng,
            distance: pathResult.distance,
            fare: fare,
            path: pathResult.path,
            timestamp: new Date(),
            status: "confirmed"
        };
        console.log("✅ Booking #" + booking.booking_id + " added to queue");
        this.bookings.push(booking);

        // 5. HASH TABLE UPDATE - Mark cab as busy
        console.log("\n5️⃣ HASH TABLE UPDATE: Marking cab as busy...");
        cab.available = false;
        console.log("✅ Cab #" + cab.cab_id + " status updated to BUSY");

        // 6. LINKED LIST - Add to ride history
        console.log("\n6️⃣ LINKED LIST: Appending ride to history...");
        const ride = {
            ride_id: this.nextRideId++,
            user_id: userId,
            cab_id: cab.cab_id,
            pickup_lat: pickupLat,
            pickup_lng: pickupLng,
            drop_lat: dropLat,
            drop_lng: dropLng,
            fare: fare,
            distance: pathResult.distance,
            timestamp: new Date()
        };
        this.rides.push(ride);
        console.log("✅ Ride #" + ride.ride_id + " appended to linked list");

        // SAVE TO LOCALSTORAGE for persistence
        saveToStorage('rides', this.rides);
        saveToStorage('bookings', this.bookings);
        saveToStorage('cabs', this.cabs);
        saveToStorage('nextRideId', this.nextRideId);
        saveToStorage('nextBookingId', this.nextBookingId);

        console.log("\n✅ === BOOKING COMPLETE ===");
        console.log("Summary:", {
            bookingId: booking.booking_id,
            user: user.name,
            cab: cab.driver_name,
            distance: pathResult.distance,
            fare: fare
        });

        // Update UI panel if it exists
        if (window.updateDataStructurePanel) {
            window.updateDataStructurePanel('success', {
                step: 'complete',
                user: user.name,
                cab: cab.driver_name,
                distance: pathResult.distance,
                fare: fare
            });
        }

        return {
            success: true,
            booking: booking,
            cab: cab,
            user: user
        };
    },

    // Book a cab with a specific driver (for driver selection simulation)
    bookCabWithDriver(userId, cabId, pickupLat, pickupLng, dropLat, dropLng, pickupAddress = null, dropAddress = null) {
        console.log("\n🚕 === BOOKING SPECIFIC DRIVER ===");
        console.log(`User: ${userId}, Cab: ${cabId}, Pickup: ${pickupAddress}`);

        // 1. Find user
        const user = this.users.find(u => u.user_id === userId);
        if (!user) return { success: false, message: "User not found" };

        // 2. Find cab
        const cab = this.cabs.find(c => c.cab_id === cabId);
        if (!cab) return { success: false, message: "Cab not found" };

        if (!cab.available) return { success: false, message: "Selected cab is no longer available" };

        // 3. Calculate details
        const distance = this.calculateDistance(pickupLat, pickupLng, dropLat, dropLng);
        const fare = this.estimateFare(distance);

        // 4. Create booking
        const booking = {
            booking_id: this.nextBookingId++,
            user_id: userId,
            cab_id: cabId,
            pickup_lat: pickupLat,
            pickup_lng: pickupLng,
            drop_lat: dropLat,
            drop_lng: dropLng,
            pickup_address: pickupAddress,
            drop_address: dropAddress,
            distance: distance,
            fare: fare,
            timestamp: new Date(),
            status: "confirmed"
        };
        this.bookings.push(booking);

        // 5. Update cab status
        cab.available = false;

        // 6. Add to ride history
        const ride = {
            ride_id: this.nextRideId++,
            user_id: userId,
            cab_id: cabId,
            pickup_lat: pickupLat,
            pickup_lng: pickupLng,
            drop_lat: dropLat,
            drop_lng: dropLng,
            pickup_address: pickupAddress,
            drop_address: dropAddress,
            fare: fare,
            distance: distance,
            timestamp: new Date()
        };
        this.rides.push(ride);

        // Save
        saveToStorage('rides', this.rides);
        saveToStorage('bookings', this.bookings);
        saveToStorage('cabs', this.cabs);
        saveToStorage('nextRideId', this.nextRideId);
        saveToStorage('nextBookingId', this.nextBookingId);

        return {
            success: true,
            booking: booking,
            cab: cab,
            user: user
        };
    },

    // Complete ride
    completeRide(cabId) {
        const cab = this.cabs.find(c => c.cab_id === cabId);
        if (cab) {
            cab.available = true;
            saveToStorage('cabs', this.cabs);
            return { success: true };
        }
        return { success: false };
    },

    // Get user ride history
    getUserHistory(userId) {
        return this.rides.filter(r => r.user_id === userId);
    },

    // Get all available cabs
    getAvailableCabs() {
        return this.cabs.filter(cab => cab.available);
    },

    // Login user
    loginUser(email, password) {
        const user = this.users.find(u => u.email === email && u.password === password);
        if (user) {
            return { success: true, user: user };
        }
        return { success: false, message: "Invalid credentials" };
    },

    // Register user
    registerUser(name, email, phone, password) {
        // Check if email already exists
        if (this.users.find(u => u.email === email)) {
            return { success: false, message: "Email already exists" };
        }

        const user = {
            user_id: this.nextUserId++,
            name: name,
            email: email,
            phone: phone,
            password: password
        };

        this.users.push(user);
        // Save to localStorage so new users persist
        saveToStorage('cabgo_users', this.users);
        saveToStorage('nextUserId', this.nextUserId);
        return { success: true, user: user };
    },

    // Add cab (admin function)
    addCab(driverName, licensePlate, latitude, longitude) {
        const cabId = 100 + this.cabs.length + 1;
        const cab = {
            cab_id: cabId,
            driver_name: driverName,
            license_plate: licensePlate,
            latitude: parseFloat(latitude),
            longitude: parseFloat(longitude),
            available: true
        };

        this.cabs.push(cab);
        saveToStorage('cabs', this.cabs);
        return { success: true, cab: cab };
    },

    // Get statistics
    getStats() {
        return {
            totalUsers: this.users.length,
            totalCabs: this.cabs.length,
            availableCabs: this.cabs.filter(c => c.available).length,
            totalRides: this.rides.length,
            totalBookings: this.bookings.length
        };
    }
};

// Export for use in pages
if (typeof window !== 'undefined') {
    window.mockData = mockData;
}
