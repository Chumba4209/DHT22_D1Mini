
from flask import Flask, request, jsonify
from pymongo import MongoClient
import datetime

app = Flask(__name__)

# MongoDB connection
client = MongoClient("localhost", 27017)
db = client["D1_Mini"]
collection_dht22 = db["dht22"]

print("MongoDB connected:", client, db, collection_dht22)

# -------------------------------
# POST: Receive DHT22 data
# -------------------------------
@app.route("/api/dht22", methods=["POST"])
def write_dht22_data():
    try:
        data = request.get_json()
        print("Received data:", data)

        # Add timestamp
        data["timestamp"] = datetime.datetime.now().isoformat()

        result = collection_dht22.insert_one(data)

        return jsonify({
            "message": "DHT22 data stored successfully",
            "id": str(result.inserted_id)
        }), 201

    except Exception as e:
        return jsonify({"error": str(e)}), 500


# -------------------------------
# GET: Fetch DHT22 data
# -------------------------------
@app.route("/api/dht22", methods=["GET"])
def get_dht22_data():
    try:
        data = list(collection_dht22.find({}, {"_id": 0}))
        return jsonify(data), 200
    except Exception as e:
        return jsonify({"error": str(e)}), 500


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
