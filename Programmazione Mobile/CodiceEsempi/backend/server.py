from flask import Flask, jsonify, request

app = Flask(__name__)

employees = [
    { "id": "001", "name": "Andrea", "surname": "Storci", "age": 24, "role": "Software Engeneer" },
    { "id": "003", "name": "Gianluca", "surname": "Coppola", "age": 41, "role": "Project Manager" },
    { "id": "025", "name": "Silvia", "surname": "Ambrosini", "age": 21, "role": "Designer" },
]

@app.route("/")
def hello_world():
    return "<p>Hello World</p>"


# Rotta API di tipo GET per far ritornare
# la lista degli impiegati
@app.route("/employees", methods=["GET"])
def get_employees():
    return jsonify(employees)

# Rotta API di tipo GET per richiedere i dati
# di un impiegato in particolare dato un certo
# ID
@app.route("/employees/<employee_id>", methods=["GET"])
def get_employee_from_id(employee_id):
    for emp in employees:
        if emp["id"] == employee_id:
            return jsonify(emp)

    return jsonify({ "error": "Employee not found" }), 404
