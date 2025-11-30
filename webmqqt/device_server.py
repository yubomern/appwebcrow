# device_server.py
# python3 device_server.py
import socket
import threading
import sys
import time
import tkinter as tk

HOST = '127.0.0.1'
PORT = 5000

device_map = {}

# simple worker that handles client socket
def handle_client(conn, addr, ui_callback=None):
    try:
        data = b''
        while True:
            chunk = conn.recv(4096)
            if not chunk:
                break
            data += chunk
            if b'\n' in chunk:
                break
        text = data.decode('utf-8', errors='ignore').strip()
        if ui_callback:
            ui_callback(text)
        parts = text.split()
        if len(parts) == 0:
            resp = "ERR empty\n"
        else:
            cmd = parts[0].lower()
            if cmd == 'getdevice' and len(parts) >= 2:
                dev = parts[1]
                val = device_map.get(dev, "")
                resp = str(val) + "\n"
            elif cmd == 'setdevice' and len(parts) >= 3:
                dev = parts[1]; arg = parts[2]
                device_map[dev] = arg
                resp = "OK\n"
            else:
                # For other commands just echo back
                resp = "ECHO: " + text + "\n"
        conn.sendall(resp.encode('utf-8'))
    except Exception as e:
        try:
            conn.sendall(("ERR: " + str(e) + "\n").encode('utf-8'))
        except:
            pass
    finally:
        conn.close()

# small Tkinter UI to display last command
class UI:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Device Server (last command)")
        self.label = tk.Label(self.root, text="No commands yet", font=("Arial", 12))
        self.label.pack(padx=10, pady=10)
        # run server in thread
        self.server_thread = threading.Thread(target=self.run_server, daemon=True)
        self.server_thread.start()
        self.root.protocol("WM_DELETE_WINDOW", self.on_close)

    def ui_callback(self, txt):
        def update():
            self.label.config(text=txt)
        self.root.after(0, update)

    def run_server(self):
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            s.bind((HOST, PORT))
            s.listen(5)
            print("Device server listening on {}:{}".format(HOST, PORT))
            while True:
                try:
                    conn, addr = s.accept()
                    threading.Thread(target=handle_client, args=(conn, addr, self.ui_callback), daemon=True).start()
                except Exception as e:
                    print("Server error:", e)
                    break

    def on_close(self):
        print("Closing UI. Server thread will exit on process termination.")
        self.root.destroy()
        sys.exit(0)

if __name__ == "__main__":
    ui = UI()
    ui.root.mainloop()
