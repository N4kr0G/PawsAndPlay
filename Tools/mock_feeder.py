"""Mock ESP32 feeder for testing the game without hardware.

Same API as Hardware/ESP32Feeder/ESP32Feeder.ino:
  GET  /status -> {"portionsToday": n, "maxPerDay": n, "cooldownLeft": s}
  POST /feed   (X-Feeder-Key) -> 200 fed | 401 bad key | 429 cooldown / daily limit (200 and 429 carry the status JSON)

Usage:
  python Tools/mock_feeder.py [--port 8099] [--key test] [--cooldown 10] [--max 20] [--today 0] [--cooldown-left 0]
Then in Saved/Config/Windows/Game.ini (not committed):
  [/Script/PawsAndPlay.PawsGameMode]
  FeederUrl="http://127.0.0.1:8099"
  FeederKey=test
"""
import argparse
import json
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

parser = argparse.ArgumentParser()
parser.add_argument("--port", type=int, default=8099)
parser.add_argument("--key", default="test")
parser.add_argument("--cooldown", type=int, default=10, help="seconds between portions")
parser.add_argument("--max", type=int, default=20, help="portions per day")
parser.add_argument("--today", type=int, default=0, help="portions already dispensed today")
parser.add_argument("--cooldown-left", type=int, default=0, help="start with this many seconds of cooldown remaining")
args = parser.parse_args()

today = args.today
last_feed = time.monotonic() - (args.cooldown - args.cooldown_left) if args.cooldown_left > 0 else None


def cooldown_left():
    if last_feed is None:
        return 0
    return max(0, int(args.cooldown - (time.monotonic() - last_feed)))


class Handler(BaseHTTPRequestHandler):
    def send_status(self, code):
        body = json.dumps({"portionsToday": today, "maxPerDay": args.max, "cooldownLeft": cooldown_left()}).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/status":
            self.send_status(200)
        else:
            self.send_error(404)

    def do_POST(self):
        global today, last_feed
        if self.path != "/feed":
            self.send_error(404)
            return
        if self.headers.get("X-Feeder-Key") != args.key:
            self.send_response(401)
            self.end_headers()
            return
        if today >= args.max or cooldown_left() > 0:
            self.send_status(429)
            return
        today += 1
        last_feed = time.monotonic()
        print(f"[mock] portion dispensed ({today}/{args.max})", flush=True)
        self.send_status(200)


print(f"[mock] feeder on http://127.0.0.1:{args.port} (key={args.key})", flush=True)
ThreadingHTTPServer(("127.0.0.1", args.port), Handler).serve_forever()
