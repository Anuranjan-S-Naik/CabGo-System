// TEMPORARY FIX for booking button - use this in browser console
// This attaches a new working event handler

document.getElementById('bookingForm').addEventListener('submit', function (e) {
    e.preventDefault();

    const pickupLat = parseFloat(document.getElementById('pickupLat').value);
    const pickupLng = parseFloat(document.getElementById('pickupLng').value);
    const dropLat = parseFloat(document.getElementById('dropLat').value);
    const dropLng = parseFloat(document.getElementById('dropLng').value);

    if (isNaN(pickupLat) || isNaN(pickupLng) || isNaN(dropLat) || isNaN(dropLng)) {
        alert('Please select both pickup and drop locations on the map');
        return;
    }

    const distance = LeafletCityMap.calculateDistance(pickupLat, pickupLng, dropLat, dropLng);
    const result = mockData.bookCab(currentUser.user_id, pickupLat, pickupLng, dropLat, dropLng);

    if (result.success) {
        alert(`✅ Booking Confirmed!\n\nBooking ID: ${result.booking.booking_id}\nCab: ${result.cab.driver_name} (${result.cab.license_plate})\nDistance: ${distance.toFixed(2)} km\nFare: ₹${result.booking.fare.toFixed(2)}\n\nYour cab will arrive soon!`);

        document.getElementById('bookingForm').reset();
        document.getElementById('fareEstimate').style.display = 'none';
        currentMap.resetSelection();
        updateCabs();
        updateStats();
    } else {
        alert('❌ ' + result.message);
    }
}, { once: false });
