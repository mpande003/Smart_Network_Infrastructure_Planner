from flask import Flask, request, jsonify, send_from_directory
import subprocess
import json
import os

app = Flask(__name__, static_url_path='', static_folder='.')

@app.route('/')
def index():
    return send_from_directory('.', 'index.html')

@app.route('/api/run', methods=['GET'])
def run_algo():
    algo = request.args.get('algo', 'kruskal')
    nodes = request.args.get('nodes', '20')
    edges = request.args.get('edges', '100')
    src = request.args.get('src', '0')
    dest = request.args.get('dest', '5')
    cap = request.args.get('cap', '500')

    binary = "./network_opt"
    if os.name == 'nt' and not os.path.exists(binary):
        binary = "./network_opt.exe"

    try:
        # Args: [binary, algo, src, dest, nodes_limit, edges_limit, capacity]
        subprocess.run([binary, algo, src, dest, nodes, edges, cap], check=True)
        
        if os.path.exists("output.json"):
            with open("output.json", "r") as f:
                data = json.load(f)
            return jsonify(data)
        else:
            return jsonify({"error": "output.json not generated"}), 500
            
    except subprocess.CalledProcessError as e:
        return jsonify({"error": str(e)}), 500
    except Exception as e:
        return jsonify({"error": str(e)}), 500

if __name__ == '__main__':
    print("Optimization Server running at http://localhost:5000")
    app.run(port=5000, debug=True)
