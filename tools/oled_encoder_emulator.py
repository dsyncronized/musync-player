#!/usr/bin/env python3
"""Temporary Pygame viewer/controller for the firmware's 128x32 SSD1306."""
import argparse
import sys

import pygame
import serial
import serial.tools.list_ports

WIDTH, HEIGHT = 128, 32
SCALE = 5
HEADER = b"\xff\x00\x80\x20"


def choose_port():
    ports = list(serial.tools.list_ports.comports())
    if not ports:
        raise RuntimeError("No serial ports found; pass the firmware port with --port")
    print("Serial ports:")
    for i, port in enumerate(ports):
        print(f"  {i}: {port.device} ({port.description})")
    choice = input("Port number: ").strip()
    return ports[int(choice)].device


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", help="ESP32 serial port (for example /dev/ttyUSB0 or COM4)")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    port = args.port or choose_port()
    link = serial.Serial(port, args.baud, timeout=0)
    pygame.init()
    screen = pygame.display.set_mode((WIDTH * SCALE, HEIGHT * SCALE + 112))
    pygame.display.set_caption("128x32 OLED + rotary encoder emulator")
    font = pygame.font.Font(None, 22)
    clock = pygame.time.Clock()
    pixels = bytearray(WIDTH * HEIGHT // 8)
    rx = bytearray()
    running = True
    encoder = pygame.Rect(34, HEIGHT * SCALE + 22, 72, 72)

    def send(command):
        link.write((command + "\n").encode("ascii"))

    while running:
        rx.extend(link.read(max(1, link.in_waiting)))
        while True:
            start = rx.find(HEADER)
            if start < 0:
                # Keep a possible partial header at the end of the buffer.
                del rx[:-3]
                break
            if len(rx) < start + len(HEADER) + len(pixels):
                del rx[:start]
                break
            frame_start = start + len(HEADER)
            pixels[:] = rx[frame_start:frame_start + len(pixels)]
            del rx[:frame_start + len(pixels)]

        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            elif event.type == pygame.KEYDOWN:
                if event.key in (pygame.K_UP, pygame.K_RIGHT):
                    send("R1")
                elif event.key in (pygame.K_DOWN, pygame.K_LEFT):
                    send("R-1")
                elif event.key in (pygame.K_RETURN, pygame.K_SPACE):
                    send("BS")
                elif event.key == pygame.K_l:
                    send("BL")
                elif event.key == pygame.K_d:
                    send("BD")
                elif event.key == pygame.K_t:
                    send("BT")
            elif event.type == pygame.MOUSEWHEEL:
                if event.y:
                    send(f"R{event.y}")
            elif event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                if encoder.collidepoint(event.pos):
                    send("BS")

        screen.fill((20, 24, 29))
        screen.fill((8, 16, 12), (0, 0, WIDTH * SCALE, HEIGHT * SCALE))
        for y in range(HEIGHT):
            for x in range(WIDTH):
                byte = pixels[x + (y // 8) * WIDTH]
                if byte & (1 << (y & 7)):
                    pygame.draw.rect(screen, (108, 255, 142),
                                     (x * SCALE, y * SCALE, SCALE, SCALE))

        label = font.render("Scroll / arrows: rotate     Click / Enter: press", True, (235, 240, 245))
        screen.blit(label, (10, HEIGHT * SCALE + 5))
        pygame.draw.circle(screen, (65, 78, 91), encoder.center, 34)
        pygame.draw.circle(screen, (135, 153, 170), encoder.center, 27, 3)
        pygame.draw.line(screen, (245, 249, 252), encoder.center,
                         (encoder.centerx, encoder.y + 11), 4)
        screen.blit(font.render("L: long   D: double   T: triple", True, (190, 200, 210)),
                    (125, HEIGHT * SCALE + 44))
        pygame.display.flip()
        clock.tick(60)

    link.close()
    pygame.quit()
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (RuntimeError, ValueError, serial.SerialException) as exc:
        print(f"Emulator: {exc}", file=sys.stderr)
        sys.exit(1)
