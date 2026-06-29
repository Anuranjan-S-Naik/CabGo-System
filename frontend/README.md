# CabGo - Cab Booking System Frontend

Modern, responsive web frontend for the Cab Booking System with interactive features.

## Features

- 🎨 **Modern UI**: Glassmorphism design with dark theme
- 🗺️ **Interactive Map**: 20×20 grid-based city map with real-time cab visualization
- 📍 **Click-to-Select**: Click on map to select pickup and drop locations
- 🚕 **Real-Time Cab Tracking**: See all available cabs on the map
- 💰 **Fare Estimation**: Instant fare calculation based on distance
- 📊 **Admin Panel**: Manage cabs and view system statistics
- 📜 **Ride History**: View all past rides with detailed information
- ✨ **Smooth Animations**: Enhanced user experience with transitions

## Pages

### 1. `index.html` - Landing Page
- Hero section with call-to-action
- Feature showcase
- Data structures explanation
- Statistics overview

### 2. `login.html` - User Login
- Email/password authentication
- Demo credentials pre-filled
- Modern glassmorphic form design

### 3. `register.html` - User Registration
- New user signup
- Form validation
- Auto-generated user IDs

### 4. `dashboard.html` - Main Booking Interface
- Interactive 20×20 grid city map
- Real-time cab visualization
- Booking form with location inputs
- Fare calculator
- Nearest cabs display
- Path visualization on map

### 5. `history.html` - Ride History
- Complete ride history table
- Total rides, spent, and distance stats
- Detailed ride information

### 6. `admin.html` - Admin Panel
- System statistics dashboard
- Add new cabs form
- View all cabs with status
- Recent bookings list
- Complete ride functionality

## Technology Stack

- **HTML5**: Semantic structure
- **CSS3**: Custom properties, flexbox, grid, animations
- **Vanilla JavaScript**: No frameworks, pure DOM manipulation
- **Canvas API**: For interactive map rendering

## Data Layer

The frontend uses a mock data layer (`js/api.js`) that simulates the C backend:

- **Mock Data Structures**:
  - Hash Table simulation for cab/user storage
  - Min-Heap algorithm for nearest cab finding
  - Simplified Dijkstra's algorithm for pathfinding
  - In-memory arrays for rides and bookings

## How to Use

1. Open `index.html` in a modern browser
2. Click "Login" and use demo credentials: `alice@email.com` / `pass123`
3. On the dashboard, click the map to select pickup location
4. Click again to select drop location
5. View estimated fare and nearest cabs
6. Click "Book Cab Now" to confirm booking
7. Visit "History" to see past rides
8. Visit "Admin" to manage cabs

## Demo Credentials

- **Email**: alice@email.com, bob@email.com, charlie@email.com
- **Password**: pass123, pass456, pass789 (respectively)

## Features Demonstration

### Data Structures in Action

1. **Min-Heap**: Find nearest cabs button uses heap-based sorting
2. **Hash Table**: Instant user/cab lookup by ID or email
3. **Graph**: City represented as 20×20 grid with adjacency
4. **Dijkstra's**: Shortest path calculation for every booking
5. **Priority Queue**: Bookings sorted by priority (Premium/Regular)
6. **Linked List**: Ride history stored in chronological order
7. **Queue**: Waiting passengers managed in FIFO order

## Responsive Design

- Mobile-friendly layouts
- Adaptive grid systems
- Touch-optimized interactions
- Breakpoints at 768px

## Color Scheme

- Primary: Indigo (#6366f1)
- Secondary: Pink (#ec4899)
- Success: Green (#10b981)
- Background: Slate dark theme
- Glassmorphism effects throughout

## Browser Compatibility

- Chrome/Edge (recommended)
- Firefox
- Safari
- Modern browsers with ES6+ support
