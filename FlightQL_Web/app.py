from flask import Flask, request, render_template
import subprocess
import os
from datetime import datetime

app = Flask(__name__)

ENGINE_PATH = os.path.join("..", "flightql.exe")

@app.route("/", methods=["GET", "POST"])
def home():

    headers = []
    rows = []
    output = ""
    message_type = ""   # ✅ NEW

    if request.method == "POST":

        query = request.form.get("query", "").strip()

        # ✅ Prevent empty query
        if not query:
            return render_template(
                "index.html",
                headers=[],
                rows=[],
                output="Please enter a query.",
                message_type="error",   # ✅ Empty = error
                current_time=datetime.now().strftime("%H:%M:%S")
            )

        process = subprocess.Popen(
            ENGINE_PATH,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            cwd=".."
        )

        out, err = process.communicate(query + "\nEXIT\n")

        # ---------------- CLEAN OUTPUT ----------------
        lines = out.splitlines()
        cleaned = []

        for line in lines:

            line = line.strip()

            if not line:
                continue

            # Skip system banner lines only
            if "Welcome to FlightQL" in line:
                continue
            if "====" in line:
                continue
            if "Shutting down FlightQL" in line:
                continue

            # Remove prompt
            if line.startswith("FlightQL>"):
                line = line.replace("FlightQL>", "").strip()

            if line:
                cleaned.append(line)

        # ---------------- PARSE OUTPUT ----------------
        if cleaned:

            # Detect table format (header + dashed line)
            if len(cleaned) >= 2 and "----" in cleaned[1]:

                headers = cleaned[0].split()

                for line in cleaned[2:]:

                    if "----" in line:
                        continue

                    values = line.split()

                    if len(values) == len(headers):
                        rows.append(values)
                    else:
                        output += line + "\n"

            else:
                # Pure system message
                output = "\n".join(cleaned)

        # ---------------- MESSAGE TYPE DETECTION ----------------
        if output:
            lower_output = output.lower()

            if any(word in lower_output for word in [
                "confirmed", "success", "added", "created", "cancelled successfully"
            ]):
                message_type = "success"

            elif any(word in lower_output for word in [
                "invalid", "error", "failed", "not allowed", "already", "duplicate"
            ]):
                message_type = "error"

    return render_template(
        "index.html",
        headers=headers,
        rows=rows,
        output=output,
        message_type=message_type,   # ✅ PASS TO HTML
        current_time=datetime.now().strftime("%H:%M:%S")
    )


if __name__ == "__main__":
    app.run(debug=True)
