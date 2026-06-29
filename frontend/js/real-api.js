/**
 * Cab Booking System - Real API Client
 * This file connects the frontend to the Python Flask backend server.
 * All data structures are maintained on the server side.
 */

const API_BASE = 'http://localhost:5000/api';

// Real API calls to backend
const realAPI = {
    // Get system status
    async getStatus() {
        const response = await fetch(`${API_BASE}/status`);
        return await response.json();
    },

    // Get all cabs (Hash Table)
    async getAllCabs() {
        const response = await fetch(`${API_BASE}/cabs`);
        return await response.json();
    },

    // Get available cabs
    async getAvailableCabs() {
        const response = await fetch(`${API_BASE}/cabs/available`);
        return await response.json();
    },

    // Find nearest cabs (Min-Heap)
    async findNearestCabs(x, y, count = 5) {
        const response = await fetch(`${API_BASE}/cabs/nearest?x=${x}&y=${y}&count=${count}`);
        return await response.json();
    },

    // Calculate route (Dijkstra)
    async calculateRoute(startX, startY, endX, endY) {
        const response = await fetch(
            `${API_BASE}/route?start_x=${startX}&start_y=${startY}&end_x=${endX}&end_y=${endY}`
        );
        return await response.json();
    },

    // Login user (Hash Table lookup)
    async login(email, password) {
        const response = await fetch(`${API_BASE}/login`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ email, password })
        });
        return await response.json();
    },

    // Book a cab (Uses all data structures)
    async bookCab(userId, pickupX, pickupY, dropX, dropY) {
        const response = await fetch(`${API_BASE}/book`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
                user_id: userId,
                pickup_x: pickupX,
                pickup_y: pickupY,
                drop_x: dropX,
                drop_y: dropY
            })
        });
        return await response.json();
    },

    // Complete a ride
    async completeRide(cabId) {
        const response = await fetch(`${API_BASE}/complete/${cabId}`, {
            method: 'POST'
        });
        return await response.json();
    },

    // Get all bookings (Queue)
    async getBookings() {
        const response = await fetch(`${API_BASE}/bookings`);
        return await response.json();
    },

    // Get ride history (Linked List)
    async getHistory(userId = null) {
        const url = userId ? `${API_BASE}/history?user_id=${userId}` : `${API_BASE}/history`;
        const response = await fetch(url);
        return await response.json();
    },

    // Get all users
    async getUsers() {
        const response = await fetch(`${API_BASE}/users`);
        return await response.json();
    },

    // View hash table structure
    async viewHashTable() {
        const response = await fetch(`${API_BASE}/hash-table`);
        return await response.json();
    }
};

// Export for use in other scripts
window.cabAPI = realAPI;

// Log that real API is loaded
console.log("🔗 Real API Client loaded - Connected to Flask Backend at", API_BASE);
