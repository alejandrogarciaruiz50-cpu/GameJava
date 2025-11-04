from flask import Flask, render_template, request

app = Flask(__name__)

@app.route('/')
def home():
    return render_template('index.html')

@app.route('/designs')
def designs():
    return render_template('designs.html')

@app.route('/partners')
def partners():
    return render_template('partners.html')

@app.route('/contact', methods=['GET', 'POST'])
def contact():
    if request.method == 'POST':
        # Aquí manejarías el envío del formulario de contacto
        return render_template('contact.html', message="¡Mensaje enviado con éxito!")
    return render_template('contact.html')

if __name__ == '__main__':
    app.run(debug=True)

app = Flask(__name__)

@app.route('/')
def home():
    return render_template('index.html')

@app.route('/designs')
def designs():
    return render_template('designs.html')

@app.route('/partners')
def partners():
    return render_template('partners.html')

@app.route('/contact', methods=['GET', 'POST'])
def contact():
    if request.method == 'POST':
        # Here you would handle the contact form submission
        # For now, we'll just render the template
        return render_template('contact.html', message="¡Mensaje enviado con éxito!")
    return render_template('contact.html')

if __name__ == '__main__':
    app.run(debug=True)
