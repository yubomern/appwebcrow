import socket
import json
import sys
import time

HOST = "127.0.0.1"
PORT = 5000

def send_set_command():
    """Send configuration or update command to device."""
    command = {
        "IDCodeAppareil": "Q04555581",
        "action": "SET",
        "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())
    }
    return json.dumps(command)

def main():
    data = send_set_command()
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.connect((HOST, PORT))
            s.sendall(data.encode())
            print(f"[SETDEVICE] Sent: {data}")
            response = s.recv(1024).decode()
            print(f"[SETDEVICE] Response: {response}")
    except Exception as e:
        print(f"[SETDEVICE] Error: {e}")

if __name__ == "__main__":
    main()
