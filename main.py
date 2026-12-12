from flask import Flask, send_from_directory

app = Flask(__name__, static_folder=None)


def protected_file(directory, filename):
    response = send_from_directory(directory, filename)
    response.headers["X-Content-Type-Options"] = "nosniff"
    response.headers["X-Frame-Options"] = "SAMEORIGIN"
    response.headers["Referrer-Policy"] = "strict-origin-when-cross-origin"
    response.headers["Permissions-Policy"] = "camera=(), microphone=(), geolocation=()"
    response.headers["Content-Security-Policy"] = (
        "default-src 'self'; "
        "script-src 'self' 'unsafe-inline' https://cdn.babylonjs.com; "
        "style-src 'self' 'unsafe-inline'; "
        "img-src 'self' data:; "
        "media-src 'none'; "
        "connect-src 'none'; "
        "frame-ancestors 'self'; "
        "base-uri 'self'; "
        "form-action 'none'"
    )
    if filename.endswith((".html", ".js", ".css")):
        response.headers["Cache-Control"] = "no-store"
    return response


@app.route('/')
def index():
    return protected_file(app.root_path, 'index.html')


@app.route('/terms.html')
def terms():
    return protected_file(app.root_path, 'terms.html')


@app.route('/LICENSE')
def license_page():
    return protected_file(app.root_path, 'LICENSE')


@app.route('/assets/<path:filename>')
def assets(filename):
    return protected_file(f'{app.root_path}/assets', filename)


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8080)
