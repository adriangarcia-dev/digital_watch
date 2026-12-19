import argparse
import math
import time
from collections import deque

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import serial

WINDOW = 500  # how many recent samples to show

def fake_reading(t):
    roll = 30.0 * math.sin(t) # tilts left and right with amplitude of 30
    pitch = 15.0 * math.sin(t * 0.5) # tilts up and down with amplitude of 15
    yaw = ((t * 20.0) % 360) - 180.0 # turns 180 degrees constantly

    return (roll, pitch, yaw)

    """Return (roll, pitch, yaw) made from sine waves at time t (seconds)."""
    # TODO: return three values using math.sin, e.g. different speeds
    # and sizes for each, like 30*sin(t), 20*sin(0.5*t), 90*sin(0.2*t)
    pass

def serial_reading(ser):
    """Read one line from the board. Return (roll, pitch, yaw) or None."""
    # TODO: readline -> decode -> strip -> split(",") -> three floats
    # wrap the conversion in try/except and return None on a bad line
    pass

def main():
    parser = argparse.ArgumentParser(description="Live viewer for watch orientation data")
    parser.add_argument("--fake", action="store_true", help="use generated data")
    parser.add_argument("--port", help="serial port, e.g. COM5")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    ser = None if args.fake else serial.Serial(args.port, args.baud, timeout=0.1)
    start = time.time()

    roll, pitch, yaw = (deque(maxlen=WINDOW) for _ in range(3))

    fig, ax = plt.subplots()
    lines = [ax.plot([], [], label=name)[0] for name in ("roll", "pitch", "yaw")]
    ax.set_xlim(0, WINDOW)
    ax.set_ylim(-180, 180)
    ax.set_xlabel("sample")
    ax.set_ylabel("degrees")
    ax.legend(loc="upper right")

    def update(_frame):
        if args.fake:
            reading = fake_reading(time.time() - start)
        else:
            reading = serial_reading(ser)
        if reading:
            for buf, value in zip((roll, pitch, yaw), reading):
                buf.append(value)
        for line, buf in zip(lines, (roll, pitch, yaw)):
            line.set_data(range(len(buf)), buf)
        return lines

    anim = FuncAnimation(fig, update, interval=20, blit=True, cache_frame_data=False)
    plt.show()

if __name__ == "__main__":
    main()