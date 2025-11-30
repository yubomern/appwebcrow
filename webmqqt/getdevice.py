import socket
import json
import time

HOST = "127.0.0.1"
PORT = 5000

def get_device_info():
    """Simulate reading device info."""
    return {
        "IDCodeAppareil": "Q04555581",
        "IDClient": "99999990",
        "arg": 1310,
        "IDPARTITION": 3,
        "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())
    }

def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.bind((HOST, PORT))
        s.listen()
        print(f"[GETDEVICE] Listening on {HOST}:{PORT}")
        
        while True:
            conn, addr = s.accept()
            with conn:
                print(f"[GETDEVICE] Connection from {addr}")
                data = conn.recv(1024).decode().strip()
                if not data:
                    continue
                print(f"[GETDEVICE] Received: {data}")
                
                if data.lower() == "get":
                    info = get_device_info()
                    response = json.dumps(info)
                    conn.sendall(response.encode())
                    print(f"[GETDEVICE] Sent: {response}")
                else:
                    conn.sendall(b"Unknown command")
