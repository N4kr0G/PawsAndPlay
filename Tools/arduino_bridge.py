"""USB bridge between the game and the Arduino feeder (Hardware/ArduinoFeeder/ArduinoFeeder.ino).

The Arduino has no Wi-Fi, so this script offers the ESP32 HTTP API on the laptop and forwards it over USB:
  GET  /status -> STATUS -> {"portionsToday": n, "maxPerDay": n, "cooldownLeft": s}
  POST /feed   (X-Feeder-Key) -> FEED -> 200 fed | 401 bad key | 429 cooldown / daily limit | 503 Arduino not reachable
The limits live on the Arduino. Opening the port restarts the board, which also resets its counters.

Usage (needs: pip install pyserial):
  python Tools/arduino_bridge.py [--serial COM7] [--port 8099] [--key test]
Then in the game's Game.ini (not committed):
  [/Script/PawsAndPlay.PawsGameMode]
  FeederUrl="http://127.0.0.1:8099"
  FeederKey=test
"""
import argparse
import json
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

import serial
from serial.tools import list_ports

parser = argparse.ArgumentParser()
parser.add_argument("--serial", help="COM port; found automatically when omitted")
parser.add_argument("--port", type=int, default=8099)
parser.add_argument("--key", default="test")
args = parser.parse_args()

ARDUINO_VIDS = {0x1A86, 0x2341, 0x2A03}  # CH340 clones, Arduino


def find_port():
    port = args.serial or next((p.device for p in list_ports.comports() if p.vid in ARDUINO_VIDS), None)
    if not port:
        raise serial.SerialException("Arduino bulunamadi, USB kablosunu kontrol edin")
    return port


class Feeder:
    def __init__(self):
        self.lock = threading.Lock()
        self.conn = None

    def connect(self):
        self.conn = serial.Serial(find_port(), 115200, timeout=4)
        # The board restarts when the port opens; it prints HAZIR once it listens.
        if self.conn.readline().strip() != b"HAZIR":
            raise serial.SerialException("Arduino acildi ama ArduinoFeeder kodu cevap vermiyor")
        print(f"[kopru] Arduino hazir: {self.conn.port}", flush=True)

    def ask(self, command):
        """Send one command. Never retried: a lost reply to FEED may still have dropped a portion."""
        with self.lock:
            try:
                if self.conn is None:
                    self.connect()
                self.conn.reset_input_buffer()
                self.conn.write(command.encode() + b"\n")
                code, body = self.conn.readline().decode("ascii", "replace").strip().split(" ", 1)
                json.loads(body)
                return int(code), body
            except (serial.SerialException, OSError, ValueError) as error:
                print(f"[kopru] HATA: {error}", flush=True)
                if self.conn is not None:
                    self.conn.close()
                    self.conn = None
                return 503, '{"error":"arduino"}'


feeder = Feeder()


class Handler(BaseHTTPRequestHandler):
    def reply(self, code, body):
        data = body.encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path == "/status":
            self.reply(*feeder.ask("STATUS"))
        else:
            self.send_error(404)

    def do_POST(self):
        if self.path != "/feed":
            self.send_error(404)
        elif self.headers.get("X-Feeder-Key") != args.key:
            self.reply(401, '{"error":"bad key"}')
        else:
            code, body = feeder.ask("FEED")
            print(f"[kopru] /feed -> {code} {body}", flush=True)
            self.reply(code, body)

    def log_message(self, *_):
        pass  # the game polls /status every 10 s


if __name__ == "__main__":
    print(f"[kopru] http://127.0.0.1:{args.port}  (kapatmak icin Ctrl+C)", flush=True)
    feeder.ask("STATUS")
    ThreadingHTTPServer(("127.0.0.1", args.port), Handler).serve_forever()
