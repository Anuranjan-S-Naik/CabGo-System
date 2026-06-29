// Interactive Map Module for Cab Booking System

class CityMap {
    constructor(canvasId, gridSize = 20) {
        this.canvas = document.getElementById(canvasId);
        this.ctx = this.canvas.getContext('2d');
        this.gridSize = gridSize;
        this.cellSize = 0;
        this.cabs = [];
        this.selectedPickup = null;
        this.selectedDrop = null;
        this.currentPath = null;

        this.colors = {
            bg: '#1e293b',
            grid: '#334155',
            road: '#475569',
            cab: '#10b981',
            cabBusy: '#94a3b8',
            pickup: '#6366f1',
            drop: '#ec4899',
            path: '#f59e0b'
        };

        this.setupCanvas();
        this.setupEventListeners();
    }

    setupCanvas() {
        this.canvas.width = this.canvas.offsetWidth;
        this.canvas.height = this.canvas.offsetHeight;
        this.cellSize = Math.min(
            this.canvas.width / this.gridSize,
            this.canvas.height / this.gridSize
        );
    }

    setupEventListeners() {
        this.canvas.addEventListener('click', (e) => this.handleClick(e));
        window.addEventListener('resize', () => {
            this.setupCanvas();
            this.draw();
        });
    }

    handleClick(e) {
        const rect = this.canvas.getBoundingClientRect();
        const x = Math.floor((e.clientX - rect.left) / this.cellSize);
        const y = Math.floor((e.clientY - rect.top) / this.cellSize);

        if (x >= 0 && x < this.gridSize && y >= 0 && y < this.gridSize) {
            if (!this.selectedPickup) {
                this.selectedPickup = { x, y };
                if (window.onPickupSelected) {
                    window.onPickupSelected(x, y);
                }
            } else if (!this.selectedDrop) {
                this.selectedDrop = { x, y };
                if (window.onDropSelected) {
                    window.onDropSelected(x, y);
                }

                // Calculate path
                if (window.mockData) {
                    const result = window.mockData.findShortestPath(
                        this.selectedPickup.x, this.selectedPickup.y,
                        this.selectedDrop.x, this.selectedDrop.y
                    );
                    this.currentPath = result.path;
                }
            } else {
                // Reset
                this.selectedPickup = { x, y };
                this.selectedDrop = null;
                this.currentPath = null;
                if (window.onPickupSelected) {
                    window.onPickupSelected(x, y);
                }
            }

            this.draw();
        }
    }

    setCabs(cabs) {
        this.cabs = cabs;
        this.draw();
    }

    resetSelection() {
        this.selectedPickup = null;
        this.selectedDrop = null;
        this.currentPath = null;
        this.draw();
    }

    draw() {
        // Clear canvas
        this.ctx.fillStyle = this.colors.bg;
        this.ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);

        // Draw grid
        this.drawGrid();

        // Draw path if exists
        if (this.currentPath) {
            this.drawPath();
        }

        // Draw selected locations
        if (this.selectedPickup) {
            this.drawLocation(this.selectedPickup.x, this.selectedPickup.y,
                this.colors.pickup, '📍');
        }

        if (this.selectedDrop) {
            this.drawLocation(this.selectedDrop.x, this.selectedDrop.y,
                this.colors.drop, '🎯');
        }

        // Draw cabs
        this.drawCabs();

        // Draw legend
        this.drawLegend();
    }

    drawGrid() {
        this.ctx.strokeStyle = this.colors.grid;
        this.ctx.lineWidth = 1;

        for (let i = 0; i <= this.gridSize; i++) {
            // Vertical lines
            this.ctx.beginPath();
            this.ctx.moveTo(i * this.cellSize, 0);
            this.ctx.lineTo(i * this.cellSize, this.gridSize * this.cellSize);
            this.ctx.stroke();

            // Horizontal lines
            this.ctx.beginPath();
            this.ctx.moveTo(0, i * this.cellSize);
            this.ctx.lineTo(this.gridSize * this.cellSize, i * this.cellSize);
            this.ctx.stroke();
        }
    }

    drawPath() {
        if (!this.currentPath || this.currentPath.length < 2) return;

        this.ctx.strokeStyle = this.colors.path;
        this.ctx.lineWidth = 3;
        this.ctx.setLineDash([5, 5]);

        this.ctx.beginPath();
        this.ctx.moveTo(
            this.currentPath[0].x * this.cellSize + this.cellSize / 2,
            this.currentPath[0].y * this.cellSize + this.cellSize / 2
        );

        for (let i = 1; i < this.currentPath.length; i++) {
            this.ctx.lineTo(
                this.currentPath[i].x * this.cellSize + this.cellSize / 2,
                this.currentPath[i].y * this.cellSize + this.cellSize / 2
            );
        }

        this.ctx.stroke();
        this.ctx.setLineDash([]);
    }

    drawLocation(x, y, color, emoji) {
        const centerX = x * this.cellSize + this.cellSize / 2;
        const centerY = y * this.cellSize + this.cellSize / 2;
        const radius = this.cellSize / 3;

        // Draw circle
        this.ctx.fillStyle = color + '40';
        this.ctx.beginPath();
        this.ctx.arc(centerX, centerY, radius, 0, Math.PI * 2);
        this.ctx.fill();

        // Draw border
        this.ctx.strokeStyle = color;
        this.ctx.lineWidth = 2;
        this.ctx.stroke();

        // Draw emoji
        this.ctx.font = `${this.cellSize / 2}px Arial`;
        this.ctx.textAlign = 'center';
        this.ctx.textBaseline = 'middle';
        this.ctx.fillText(emoji, centerX, centerY);
    }

    drawCabs() {
        this.cabs.forEach(cab => {
            const centerX = cab.x * this.cellSize + this.cellSize / 2;
            const centerY = cab.y * this.cellSize + this.cellSize / 2;
            const radius = this.cellSize / 4;

            // Draw cab circle
            this.ctx.fillStyle = cab.available ? this.colors.cab : this.colors.cabBusy;
            this.ctx.beginPath();
            this.ctx.arc(centerX, centerY, radius, 0, Math.PI * 2);
            this.ctx.fill();

            // Draw cab icon
            this.ctx.font = `${this.cellSize / 3}px Arial`;
            this.ctx.textAlign = 'center';
            this.ctx.textBaseline = 'middle';
            this.ctx.fillText('🚕', centerX, centerY);

            // Pulse animation for available cabs
            if (cab.available) {
                this.ctx.strokeStyle = this.colors.cab + '40';
                this.ctx.lineWidth = 2;
                this.ctx.beginPath();
                this.ctx.arc(centerX, centerY, radius * 1.5, 0, Math.PI * 2);
                this.ctx.stroke();
            }
        });
    }

    drawLegend() {
        const legendX = 10;
        const legendY = 10;
        const lineHeight = 25;

        this.ctx.font = '14px Inter, sans-serif';
        this.ctx.textAlign = 'left';
        this.ctx.textBaseline = 'top';

        const legends = [
            { color: this.colors.cab, text: '🚕 Available Cab' },
            { color: this.colors.cabBusy, text: '🚕 Busy Cab' },
            { color: this.colors.pickup, text: '📍 Pickup Point' },
            { color: this.colors.drop, text: '🎯 Drop Point' }
        ];

        // Background
        this.ctx.fillStyle = 'rgba(30, 41, 59, 0.9)';
        this.ctx.fillRect(legendX - 5, legendY - 5, 180, legends.length * lineHeight + 10);

        legends.forEach((legend, i) => {
            this.ctx.fillStyle = legend.color;
            this.ctx.fillText(legend.text, legendX, legendY + i * lineHeight);
        });
    }
}

// Export
if (typeof window !== 'undefined') {
    window.CityMap = CityMap;
}
