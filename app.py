from flask import Flask, render_template, request
import subprocess
import re

app = Flask(__name__)

def highlight_text(text, query):
    pattern = re.compile(re.escape(query), re.IGNORECASE)
    return pattern.sub(f"<span class='highlight'>{query}</span>", text)

@app.route("/", methods=["GET", "POST"])
def index():
    suggestions = ""
    results = ""
    typo_text = ""

    if request.method == "POST":
        query = request.form["query"]

        process = subprocess.Popen(
            ["search.exe"],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True
        )

        output, _ = process.communicate(query + "\n")
        lines = output.split("\n")

        active_query = query
        mode = None

        for line in lines:

            if line.startswith("DidYouMean:"):
                active_query = line.split(":")[1].strip()
                typo_text = active_query
                continue

            if "Suggestions:" in line:
                mode = "suggestions"
                continue

            if "Ranked Results:" in line:
                mode = "results"
                continue

            if not line.strip():
                continue

            highlighted = highlight_text(line, active_query)

            if mode == "suggestions":
                suggestions += f"<span class='chip' onclick=\"searchSuggestion('{line}')\">{highlighted}</span>"

            elif mode == "results":
                results += highlighted + "<br>"

    return render_template(
        "index.html",
        suggestions=suggestions,
        results=results,
        typos=typo_text
    )

if __name__ == "__main__":
    app.run(debug=True)

