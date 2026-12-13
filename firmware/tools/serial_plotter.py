import serial
import threading
import tkinter as tk
from tkinter import scrolledtext
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.animation import FuncAnimation
from collections import defaultdict, deque
import itertools
import time
import csv

# --- konfiguracja portu szeregowego ---
SERIAL_PORT = "/dev/cu.usbserial-0001"  # <- zmień na swój port
BAUD_RATE = 115200
TIME_WINDOW_MS = 5000  # 5 sekund
Y_MIN, Y_MAX = -270, 270  # stała oś Y

# dane: {nazwa: deque wartości}, {nazwa: deque czasu w ms}
measurements = defaultdict(lambda: deque())
timestamps = defaultdict(lambda: deque())
current_values = {}

# --- GUI z Tkinter ---
root = tk.Tk()
root.title("Serial Monitor")

# okienko logów
log_box = scrolledtext.ScrolledText(root, width=80, height=10)
log_box.pack(padx=10, pady=10)

# ramka na aktualne wartości
value_frame = tk.Frame(root)
value_frame.pack(pady=5)
value_labels = {}

# ramka na przyciski
button_frame = tk.Frame(root)
button_frame.pack(pady=5)

# --- Matplotlib osadzony w Tkinter ---
fig, ax = plt.subplots(figsize=(7,4))
canvas = FigureCanvasTkAgg(fig, master=root)
canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

# linie {nazwa: Line2D} i kolory
lines = {}
colors = itertools.cycle(plt.cm.tab10.colors)
line_colors = {}

# --- zmienne do logowania CSV ---
logging_enabled = False
csv_file = None
csv_writer = None

def toggle_logging():
    global logging_enabled, csv_file, csv_writer
    if not logging_enabled:
        filename = f"measurements_{int(time.time())}.csv"
        csv_file = open(filename, "w", newline="")
        csv_writer = csv.writer(csv_file)
        csv_writer.writerow(["timestamp_ms", "name", "value"])  # nagłówki
        logging_enabled = True
        log_box.insert(tk.END, f"[INFO] Rozpoczęto logowanie do {filename}\n")
        log_box.see(tk.END)
        log_button.config(text="Stop Logging")
    else:
        logging_enabled = False
        if csv_file:
            csv_file.close()
            csv_file = None
        log_box.insert(tk.END, "[INFO] Zakończono logowanie\n")
        log_box.see(tk.END)
        log_button.config(text="Start Logging")

log_button = tk.Button(button_frame, text="Start Logging", command=toggle_logging)
log_button.pack()

# --- funkcje rysowania ---
def update_plot(frame):
    ax.clear()
    now = int(time.time() * 1000)

    for name, data in measurements.items():
        if not data:
            continue
        # usuń stare dane
        while timestamps[name] and (now - timestamps[name][0] > TIME_WINDOW_MS):
            timestamps[name].popleft()
            data.popleft()

        times = [t - now for t in timestamps[name]]
        if name not in line_colors:
            line_colors[name] = next(colors)
        ax.plot(times, list(data), label=name, color=line_colors[name])

    ax.set_xlim(-TIME_WINDOW_MS, 0)
    ax.set_ylim(Y_MIN, Y_MAX)
    ax.set_title("Pomiary [MEASUREMENT]")
    ax.set_xlabel("Czas [ms]")
    ax.set_ylabel("Wartość")
    ax.grid(True)
    ax.legend()
    canvas.draw_idle()

ani = FuncAnimation(fig, update_plot, interval=100)

# --- aktualizacja etykiet w GUI ---
def update_labels():
    for name, value in current_values.items():
        if name not in value_labels:
            lbl = tk.Label(value_frame, text=f"{name}: {value:.2f}")
            lbl.pack(anchor="w")
            value_labels[name] = lbl
        else:
            value_labels[name].config(text=f"{name}: {value:.2f}")
    root.after(200, update_labels)

# --- odczyt portu szeregowego ---
def serial_reader():
    global csv_writer
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    except Exception as e:
        log_box.insert(tk.END, f"[ERROR] Nie można otworzyć portu szeregowego: {e}\n")
        log_box.see(tk.END)
        return

    while True:
        try:
            line = ser.readline().decode("utf-8").strip()
            if not line:
                continue

            if line.startswith("[MEASUREMENT]"):
                try:
                    _, rest = line.split("] ", 1)
                    name, value = rest.split(":", 1)
                    name = name.strip()
                    value = float(value.strip())
                    ts = int(time.time() * 1000)

                    measurements[name].append(value)
                    timestamps[name].append(ts)
                    current_values[name] = value

                    if logging_enabled and csv_writer:
                        csv_writer.writerow([ts, name, value])

                except Exception as e:
                    log_box.insert(tk.END, f"[PARSER ERROR] {line} -> {e}\n")
                    log_box.see(tk.END)
            else:
                log_box.insert(tk.END, line + "\n")
                log_box.see(tk.END)

        except Exception as e:
            log_box.insert(tk.END, f"[EXCEPTION] {e}\n")
            log_box.see(tk.END)

# --- uruchomienie wątku odczytu szeregowego ---
threading.Thread(target=serial_reader, daemon=True).start()

# --- start aplikacji ---
update_labels()
root.mainloop()
