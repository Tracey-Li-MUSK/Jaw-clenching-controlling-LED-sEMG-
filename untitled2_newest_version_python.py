# -*- coding: utf-8 -*-
"""
Created on Tue Dec  2 21:14:26 2025

@author: X1
"""

import socket
import time
import matplotlib.pyplot as plt 

## UDP Configuration Setup
UDP_IP = "0.0.0.0"
UDP_PORT = 12345
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))
sock.settimeout(2.0)

##Create the variable
plot_data = [] 

print(f"listening port {UDP_PORT} ... (record for 20 seconds)")

start_time = time.time()

while True:
    # examine the time：when we reach 20 seconds, break
    if time.time() - start_time > 20:
        print("\n\nTime is up！Generating Chart...")
        break

    try:
        data, addr = sock.recvfrom(1024)
        print(len(data))
        val_str = data.decode().strip()
        
        if val_str:
            val = int(val_str)
            # Print vertical lines on the terminal to display signal strength in real time
            # The maximum ADC: 12 bit 
            bar_length = int(val / 100) 
            print("|" * bar_length) 
            print(val)
            # --------------------------------
            
            # 
            plot_data.append(val)
            
    except socket.timeout:
        continue
    except Exception as e:
        print("Wrong:", e)

# --- After the loop, print the figure ---
plt.figure(figsize=(10, 5))
plt.plot(plot_data)
plt.title("EMG Signal (20 Seconds)")
plt.ylabel("Value")
plt.show()