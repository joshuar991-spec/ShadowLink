import sys
import time
from datetime import datetime

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    print("pyserial not installed. Install with: pip install pyserial")
    sys.exit(1)

DEFAULT_PORT = None  # Auto-pick by default; override via --port
BAUD = 115200


def pick_port(preferred: str | None) -> str | None:
    ports = list_ports.comports()
    if preferred:
        return preferred
    if not ports:
        return None
    # Prefer ESP32-S3 descriptors if visible
    for p in ports:
        desc = (p.description or "").lower()
        if "esp32" in desc or "cp210" in desc or "usb serial" in desc or "silicon labs" in desc or "ch340" in desc:
            return p.device
    return ports[0].device


def open_serial(port: str, baud: int):
    return serial.Serial(port=port, baudrate=baud, timeout=0.25)


def main():
    # Optional command-line override: --port COMx
    override = None
    if len(sys.argv) >= 3 and sys.argv[1] == "--port":
        override = sys.argv[2]
    preferred = DEFAULT_PORT
    port = pick_port(override or preferred)
    if not port:
        print("No serial ports found.")
        sys.exit(2)
    print(f"Connecting to {port} @ {BAUD}…")

    ser = None
    while True:
        try:
            if ser is None or not ser.is_open:
                ser = open_serial(port, BAUD)
                print(f"[{datetime.now().isoformat()}] Opened {port}")
            data = ser.readline()
            if data:
                try:
                    text = data.decode("utf-8", errors="replace").rstrip()
                except Exception:
                    text = str(data)
                print(f"[{datetime.now().isoformat()}] {text}")
            else:
                # small sleep to avoid busy loop
                time.sleep(0.05)
        except serial.SerialException as e:
            print(f"[{datetime.now().isoformat()}] Serial error: {e}")
            if ser:
                try:
                    ser.close()
                except Exception:
                    pass
                ser = None
            time.sleep(1.0)
            # re-pick port in case it changed
            port = pick_port(preferred)
            continue
        except KeyboardInterrupt:
            print("Exiting monitor…")
            break
        except Exception as e:
            print(f"[{datetime.now().isoformat()}] Unexpected error: {e}")
            time.sleep(0.5)

    if ser and ser.is_open:
        try:
            ser.close()
        except Exception:
            pass


if __name__ == "__main__":
    main()
