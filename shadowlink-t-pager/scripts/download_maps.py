#!/usr/bin/env python3
"""
ShadowLink Map Tile Downloader
Downloads OpenStreetMap tiles for offline use on T-Pager

Usage:
    python download_maps.py --lat 37.7749 --lon -122.4194 --zoom 12 --radius 2
    
This will download a grid of tiles around the specified location.
"""

import os
import sys
import time
import urllib.request
import argparse
from math import radians, cos, log, tan, pi, floor

def deg2num(lat_deg, lon_deg, zoom):
    """Convert latitude, longitude to tile coordinates"""
    lat_rad = radians(lat_deg)
    n = 2.0 ** zoom
    xtile = int((lon_deg + 180.0) / 360.0 * n)
    ytile = int((1.0 - log(tan(lat_rad) + (1 / cos(lat_rad))) / pi) / 2.0 * n)
    return (xtile, ytile)

def download_tile(zoom, x, y, output_dir, server="https://tile.openstreetmap.org"):
    """Download a single map tile"""
    url = f"{server}/{zoom}/{x}/{y}.png"
    tile_dir = os.path.join(output_dir, "shadowlink", "maps", str(zoom), str(x))
    os.makedirs(tile_dir, exist_ok=True)
    
    tile_path = os.path.join(tile_dir, f"{y}.png")
    
    if os.path.exists(tile_path):
        print(f"✓ Tile {zoom}/{x}/{y} already exists")
        return True
    
    try:
        headers = {
            'User-Agent': 'ShadowLink-MapDownloader/1.0'
        }
        req = urllib.request.Request(url, headers=headers)
        
        print(f"Downloading tile {zoom}/{x}/{y}...", end=' ')
        with urllib.request.urlopen(req, timeout=10) as response:
            data = response.read()
            with open(tile_path, 'wb') as f:
                f.write(data)
        print("OK")
        
        # Be polite to OSM servers
        time.sleep(0.1)
        return True
        
    except Exception as e:
        print(f"FAILED: {e}")
        return False

def download_area(lat, lon, zoom, radius, output_dir):
    """Download tiles in a grid around the center point"""
    center_x, center_y = deg2num(lat, lon, zoom)
    
    print(f"\nDownloading map area:")
    print(f"  Center: {lat:.4f}, {lon:.4f}")
    print(f"  Zoom level: {zoom}")
    print(f"  Radius: {radius} tiles")
    print(f"  Total tiles: {(2*radius+1)**2}")
    print(f"  Output: {output_dir}")
    print()
    
    total = 0
    success = 0
    
    for dx in range(-radius, radius + 1):
        for dy in range(-radius, radius + 1):
            x = center_x + dx
            y = center_y + dy
            total += 1
            
            if download_tile(zoom, x, y, output_dir):
                success += 1
    
    print(f"\nDownload complete: {success}/{total} tiles")
    return success == total

def download_world_preset(preset, output_dir):
    """Download preset map areas"""
    presets = {
        "us-cities": [
            (40.7128, -74.0060, 12, 3),   # New York
            (34.0522, -118.2437, 12, 3),  # Los Angeles
            (41.8781, -87.6298, 12, 3),   # Chicago
            (29.7604, -95.3698, 12, 3),   # Houston
            (33.4484, -112.0740, 12, 3),  # Phoenix
        ],
        "world-overview": [
            (0, 0, 3, 4),  # World overview
        ],
        "north-america": [
            (40, -100, 5, 5),  # North America
        ],
    }
    
    if preset not in presets:
        print(f"Unknown preset: {preset}")
        print(f"Available presets: {', '.join(presets.keys())}")
        return False
    
    locations = presets[preset]
    print(f"Downloading preset: {preset} ({len(locations)} areas)")
    
    for i, (lat, lon, zoom, radius) in enumerate(locations, 1):
        print(f"\n[{i}/{len(locations)}] Area: {lat:.2f}, {lon:.2f}")
        download_area(lat, lon, zoom, radius, output_dir)
    
    return True

def main():
    parser = argparse.ArgumentParser(
        description="Download OpenStreetMap tiles for ShadowLink T-Pager offline use"
    )
    
    parser.add_argument("--lat", type=float, help="Center latitude")
    parser.add_argument("--lon", type=float, help="Center longitude")
    parser.add_argument("--zoom", type=int, default=12, 
                       help="Zoom level (1-18, default: 12)")
    parser.add_argument("--radius", type=int, default=2,
                       help="Tile radius around center (default: 2)")
    parser.add_argument("--output", default=".",
                       help="Output directory (default: current dir)")
    parser.add_argument("--preset", 
                       help="Download preset areas (us-cities, world-overview, north-america)")
    parser.add_argument("--server", default="https://tile.openstreetmap.org",
                       help="Tile server URL")
    
    args = parser.parse_args()
    
    if args.preset:
        download_world_preset(args.preset, args.output)
    elif args.lat is not None and args.lon is not None:
        download_area(args.lat, args.lon, args.zoom, args.radius, args.output)
    else:
        parser.print_help()
        print("\nExamples:")
        print("  # Download San Francisco area:")
        print("  python download_maps.py --lat 37.7749 --lon -122.4194 --zoom 12 --radius 3")
        print("\n  # Download world overview:")
        print("  python download_maps.py --preset world-overview")
        print("\n  # Download major US cities:")
        print("  python download_maps.py --preset us-cities")

if __name__ == "__main__":
    main()
