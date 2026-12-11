from flask import Flask, send_from_directory

app = Flask(__name__, static_folder=None)


@app.route('/')
def index():
    return send_from_directory(app.root_path, 'index.html')


@app.route('/terms.html')
def terms():
    return send_from_directory(app.root_path, 'terms.html')


@app.route('/LICENSE')
def license_page():
    return send_from_directory(app.root_path, 'LICENSE')


@app.route('/assets/<path:filename>')
def assets(filename):
    return send_from_directory(f'{app.root_path}/assets', filename)


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8080)
