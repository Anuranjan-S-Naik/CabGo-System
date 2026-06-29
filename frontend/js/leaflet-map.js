// Leaflet.js Map Integration for Cab Booking System
// Uses OpenStreetMap and real latitude/longitude coordinates

class LeafletCityMap {
    constructor(mapContainerId, cityCenter = { lat: 19.0760, lng: 72.8777 }) {
        // Default to Mumbai, India
        this.mapContainer = mapContainerId;
        this.cityCenter = cityCenter;
        this.map = null;
        this.cabs = [];
        this.cabMarkers = [];
        this.pickupMarker = null;
        this.dropMarker = null;
        this.routePolyline = null;

        this.initializeMap();
    }

    initializeMap() {
        // Create Leaflet map centered on the city
        this.map = L.map(this.mapContainer).setView(
            [this.cityCenter.lat, this.cityCenter.lng],
            13 // Zoom level
        );

        // Add OpenStreetMap tiles
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            attribution: '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors',
            maxZoom: 19,
            minZoom: 11
        }).addTo(this.map);

        // Handle map clicks for location selection
        this.map.on('click', (e) => this.handleMapClick(e));

        // Add scale control
        L.control.scale().addTo(this.map);
    }

    handleMapClick(e) {
        const lat = e.latlng.lat;
        const lng = e.latlng.lng;

        if (!this.pickupMarker) {
            // Set pickup location
            this.setPickupLocation(lat, lng);
            if (window.onPickupSelected) {
                window.onPickupSelected(lat, lng);
            }
        } else if (!this.dropMarker) {
            // Set drop location
            this.setDropLocation(lat, lng);
            if (window.onDropSelected) {
                window.onDropSelected(lat, lng);
            }
        } else {
            // Reset and start over
            this.resetSelection();
            this.setPickupLocation(lat, lng);
            if (window.onPickupSelected) {
                window.onPickupSelected(lat, lng);
            }
        }
    }

    setPickupLocation(lat, lng) {
        // Remove existing pickup marker if any
        if (this.pickupMarker) {
            this.map.removeLayer(this.pickupMarker);
        }

        // Create green pickup marker
        const pickupIcon = L.divIcon({
            html: '<div style="background-color: #6366f1; width: 30px; height: 30px; border-radius: 50%; display: flex; align-items: center; justify-content: center; border: 3px solid white; box-shadow: 0 2px 8px rgba(0,0,0,0.3);">📍</div>',
            className: 'custom-marker',
            iconSize: [30, 30],
            iconAnchor: [15, 15]
        });

        this.pickupMarker = L.marker([lat, lng], { icon: pickupIcon })
            .addTo(this.map)
            .bindPopup('<b>Pickup Location</b><br>Click on the map again to set drop location')
            .openPopup();
    }

    setDropLocation(lat, lng) {
        // Remove existing drop marker if any
        if (this.dropMarker) {
            this.map.removeLayer(this.dropMarker);
        }

        // Create red drop marker
        const dropIcon = L.divIcon({
            html: '<div style="background-color: #ec4899; width: 30px; height: 30px; border-radius: 50%; display: flex; align-items: center; justify-content: center; border: 3px solid white; box-shadow: 0 2px 8px rgba(0,0,0,0.3);">🎯</div>',
            className: 'custom-marker',
            iconSize: [30, 30],
            iconAnchor: [15, 15]
        });

        this.dropMarker = L.marker([lat, lng], { icon: dropIcon })
            .addTo(this.map)
            .bindPopup('<b>Drop Location</b>')
            .openPopup();

        // Draw route line between pickup and drop
        this.drawRoute();
    }

    async drawRoute() {
        if (this.pickupMarker && this.dropMarker) {
            // Remove existing route
            if (this.routePolyline) {
                this.map.removeLayer(this.routePolyline);
            }

            const pickupLatLng = this.pickupMarker.getLatLng();
            const dropLatLng = this.dropMarker.getLatLng();

            try {
                // Use OSRM API to get actual road route
                const osrmUrl = `https://router.project-osrm.org/route/v1/driving/${pickupLatLng.lng},${pickupLatLng.lat};${dropLatLng.lng},${dropLatLng.lat}?overview=full&geometries=geojson`;

                const response = await fetch(osrmUrl);
                const data = await response.json();

                if (data.code === 'Ok' && data.routes && data.routes.length > 0) {
                    // Extract route coordinates from OSRM response
                    const routeCoordinates = data.routes[0].geometry.coordinates.map(coord => [coord[1], coord[0]]);

                    // Draw the road-following route
                    this.routePolyline = L.polyline(
                        routeCoordinates,
                        {
                            color: '#3b82f6',
                            weight: 4,
                            opacity: 0.7,
                            dashArray: '10, 10'
                        }
                    ).addTo(this.map);

                    // Calculate and display route info
                    const distance = (data.routes[0].distance / 1000).toFixed(2); // km
                    const duration = Math.round(data.routes[0].duration / 60); // minutes

                    // Update drop marker popup with route info
                    this.dropMarker.bindPopup(`
                        <b>Drop Location</b><br>
                        Distance: ${distance} km<br>
                        Est. Time: ${duration} min
                    `).openPopup();

                    // Fit map bounds to show entire route
                    const bounds = L.latLngBounds(routeCoordinates);
                    this.map.fitBounds(bounds, { padding: [50, 50] });
                } else {
                    throw new Error('No route found');
                }
            } catch (error) {
                console.error('Error fetching route:', error);
                // Fallback to straight line if routing fails
                this.routePolyline = L.polyline(
                    [pickupLatLng, dropLatLng],
                    {
                        color: '#3b82f6',
                        weight: 4,
                        opacity: 0.7,
                        dashArray: '10, 10'
                    }
                ).addTo(this.map);

                // Fit map bounds to show both markers
                const bounds = L.latLngBounds([pickupLatLng, dropLatLng]);
                this.map.fitBounds(bounds, { padding: [50, 50] });
            }
        }
    }

    setCabs(cabs) {
        // Remove existing cab markers
        this.cabMarkers.forEach(marker => this.map.removeLayer(marker));
        this.cabMarkers = [];
        this.cabs = cabs;

        // Add new cab markers
        cabs.forEach(cab => {
            const cabIcon = L.divIcon({
                html: `<div style="font-size: 24px; filter: ${cab.available ? 'none' : 'grayscale(100%)'}"}>🚕</div>`,
                className: 'cab-marker',
                iconSize: [30, 30],
                iconAnchor: [15, 15]
            });

            const marker = L.marker([cab.latitude, cab.longitude], { icon: cabIcon })
                .addTo(this.map)
                .bindPopup(`
                    <b>${cab.driver_name}</b><br>
                    License: ${cab.license_plate}<br>
                    Status: ${cab.available ? '<span style="color: #10b981">Available</span>' : '<span style="color: #94a3b8">Busy</span>'}
                `);

            this.cabMarkers.push(marker);
        });
    }

    resetSelection() {
        // Remove markers
        if (this.pickupMarker) {
            this.map.removeLayer(this.pickupMarker);
            this.pickupMarker = null;
        }
        if (this.dropMarker) {
            this.map.removeLayer(this.dropMarker);
            this.dropMarker = null;
        }
        if (this.routePolyline) {
            this.map.removeLayer(this.routePolyline);
            this.routePolyline = null;
        }
    }

    // Calculate distance between two lat/lng points (Haversine formula)
    static calculateDistance(lat1, lng1, lat2, lng2) {
        const R = 6371; // Earth's radius in km
        const dLat = (lat2 - lat1) * Math.PI / 180;
        const dLng = (lng2 - lng1) * Math.PI / 180;
        const a = Math.sin(dLat / 2) * Math.sin(dLat / 2) +
            Math.cos(lat1 * Math.PI / 180) * Math.cos(lat2 * Math.PI / 180) *
            Math.sin(dLng / 2) * Math.sin(dLng / 2);
        const c = 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1 - a));
        const distance = R * c;
        return distance; // Returns distance in km
    }
}

// Export
if (typeof window !== 'undefined') {
    window.LeafletCityMap = LeafletCityMap;
}
