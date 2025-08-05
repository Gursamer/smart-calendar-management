from flask import Flask, jsonify, send_from_directory, make_response, request
from flask_cors import CORS
import os
from datetime import datetime

app = Flask(__name__)
CORS(app)  # Enable CORS for all routes

# Enhanced appointment data structure with date as string and time as string
appointments_data = [
    {"id": 1, "day": "2023-07-31", "start": "10:00", "end": "11:00", "title": "Meeting with team", "description": "", "category": "Work"},
    {"id": 2, "day": "2023-07-31", "start": "14:00", "end": "15:00", "title": "Doctor's appointment", "description": "", "category": "Health"},
    {"id": 3, "day": "2023-08-01", "start": "12:00", "end": "13:00", "title": "Lunch with client", "description": "", "category": "Social"},
    {"id": 4, "day": "2023-08-02", "start": "09:00", "end": "10:00", "title": "Project review", "description": "", "category": "Work"}
]

@app.route('/appointments', methods=['GET'])
def get_appointments():
    try:
        # Format the appointments for the frontend including description and date
        formatted_appointments = [
            f"{appt['title']} at {appt['start']} on {appt['day']} - {appt['description']}"
            for appt in appointments_data
        ]
        return jsonify(formatted_appointments)
    except Exception as e:
        return jsonify({"error": str(e)}), 500

@app.route('/appointments', methods=['POST'])
def add_appointment():
    try:
        data = request.get_json()
        if not data or 'title' not in data or 'day' not in data or 'start' not in data or 'end' not in data:
            return jsonify({'error': 'Missing required appointment fields'}), 400
        new_id = max([appt['id'] for appt in appointments_data], default=0) + 1
        new_appointment = {
            'id': new_id,
            'title': data['title'].strip(),
            'day': data['day'],  # store as string date
            'start': data['start'],  # store as string time
            'end': data['end'],      # store as string time
            'description': data.get('description', '').strip(),
            'category': data.get('category', 'General').strip()
        }
        appointments_data.append(new_appointment)
        return jsonify({'message': 'Appointment added successfully'}), 201
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/appointments/<int:appointment_id>', methods=['PUT'])
def update_appointment(appointment_id):
    try:
        data = request.get_json()
        if not data:
            return jsonify({'error': 'Missing request data'}), 400
        for appt in appointments_data:
            if appt['id'] == appointment_id:
                appt['title'] = data.get('title', appt['title']).strip()
                appt['day'] = data.get('day', appt['day'])  # keep as string
                appt['start'] = data.get('start', appt['start'])  # keep as string
                appt['end'] = data.get('end', appt['end'])        # keep as string
                appt['description'] = data.get('description', appt.get('description', '')).strip()
                appt['category'] = data.get('category', appt.get('category', 'General')).strip()
                return jsonify({'message': 'Appointment updated successfully'})
        return jsonify({'error': 'Appointment not found'}), 404
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/appointments/<int:appointment_id>', methods=['DELETE'])
def delete_appointment(appointment_id):
    try:
        global appointments_data
        appointments_data = [appt for appt in appointments_data if appt['id'] != appointment_id]
        return jsonify({'message': 'Appointment deleted successfully'})
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/')
def serve_index():
    current_dir = os.path.dirname(os.path.abspath(__file__))
    frontend_dir = os.path.join(current_dir, '..', 'frontend')
    return send_from_directory(frontend_dir, 'index.html')

@app.route('/favicon.ico')
def favicon():
    return send_from_directory(os.path.join(app.root_path, 'static'),
                              'favicon.ico', mimetype='image/vnd.microsoft.icon')

if __name__ == '__main__':
    app.run(debug=True, host='127.0.0.1', port=5000)
