cat > ~/teth_receiver/app.py <<'PY'
from flask import Flask, request, jsonify
from datetime import datetime
import json
import os

app = Flask(__name__)

LOG_FILE = os.path.expanduser("~/teth_receiver/received_log.jsonl")

@app.route("/ingest", methods=["POST"])
def ingest():
    data = request.get_json(silent=True)
    if data is None:
        return jsonify({"ok": False, "error": "invalid json"}), 400

    record = {
        "received_at": datetime.now().isoformat(),
        "remote_addr": request.remote_addr,
        "data": data
    }

    with open(LOG_FILE, "a", encoding="utf-8") as f:
        f.write(json.dumps(record, ensure_ascii=False) + "\n")

    print("RECEIVED:", record)
    return jsonify({"ok": True, "received": data}), 200

@app.route("/", methods=["GET"])
def root():
    return "server2 receiver alive\n", 200

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
PY