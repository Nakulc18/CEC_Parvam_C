import json
import os
from datetime import datetime
from flask import Flask, render_template, request, redirect, url_for, flash

app = Flask(__name__)
app.secret_key = "change-this-secret-key"

@app.context_processor
def inject_current_year():
    return {"current_year": datetime.now().year}

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
USERS_FILE = os.path.join(BASE_DIR, "users.json")
TASKS_FILE = os.path.join(BASE_DIR, "tasks.json")


def ensure_json_file(path):
    """Create the JSON file if it does not exist and initialize with an empty list."""
    if not os.path.exists(path):
        with open(path, "w", encoding="utf-8") as file:
            json.dump([], file, indent=4)


def load_users():
    """Load the list of registered users from users.json."""
    ensure_json_file(USERS_FILE)
    try:
        with open(USERS_FILE, "r", encoding="utf-8") as file:
            return json.load(file)
    except (json.JSONDecodeError, IOError):
        return []


def save_users(users):
    """Save the list of users to users.json."""
    ensure_json_file(USERS_FILE)
    with open(USERS_FILE, "w", encoding="utf-8") as file:
        json.dump(users, file, indent=4)


def load_tasks():
    """Load the list of tasks from tasks.json."""
    ensure_json_file(TASKS_FILE)
    try:
        with open(TASKS_FILE, "r", encoding="utf-8") as file:
            return json.load(file)
    except (json.JSONDecodeError, IOError):
        return []


def save_tasks(tasks):
    """Save the list of tasks to tasks.json."""
    ensure_json_file(TASKS_FILE)
    with open(TASKS_FILE, "w", encoding="utf-8") as file:
        json.dump(tasks, file, indent=4)


@app.route("/")
def index():
    """Render the dashboard with task statistics."""
    tasks = load_tasks()
    total_tasks = len(tasks)
    completed_tasks = len([task for task in tasks if task.get("status") == "Complete"])
    pending_tasks = total_tasks - completed_tasks
    return render_template(
        "index.html",
        total_tasks=total_tasks,
        completed_tasks=completed_tasks,
        pending_tasks=pending_tasks,
    )


@app.route("/register", methods=["GET", "POST"])
def register():
    """Render the user registration page and handle registration requests."""
    if request.method == "POST":
        full_name = request.form.get("full_name", "").strip()
        email = request.form.get("email", "").strip().lower()
        password = request.form.get("password", "").strip()

        if not full_name or not email or not password:
            flash("All fields are required.", "danger")
            return redirect(url_for("register"))

        users = load_users()
        if any(user.get("email") == email for user in users):
            flash("This email is already registered.", "danger")
            return redirect(url_for("register"))

        users.append({
            "full_name": full_name,
            "email": email,
            "password": password,
        })
        save_users(users)
        flash("Registration successful. You may now create tasks.", "success")
        return redirect(url_for("register"))

    return render_template("register.html")


@app.route("/create-task", methods=["GET", "POST"])
def create_task():
    """Render the task creation page and handle new task submission."""
    if request.method == "POST":
        title = request.form.get("title", "").strip()
        description = request.form.get("description", "").strip()

        if not title or not description:
            flash("Task title and description are required.", "danger")
            return redirect(url_for("create_task"))

        tasks = load_tasks()
        task_id = max([task.get("id", 0) for task in tasks], default=0) + 1

        tasks.append({
            "id": task_id,
            "title": title,
            "description": description,
            "created_at": datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
            "status": "Not Complete",
        })
        save_tasks(tasks)
        flash("Task created successfully.", "success")
        return redirect(url_for("create_task"))

    return render_template("create_task.html")


@app.route("/tasks")
def task_list():
    """Render the paginated task list."""
    tasks = load_tasks()
    page = request.args.get("page", 1)
    try:
        page = int(page)
    except ValueError:
        page = 1

    tasks_per_page = 5
    total_tasks = len(tasks)
    start = (page - 1) * tasks_per_page
    end = start + tasks_per_page
    paginated_tasks = tasks[start:end]
    has_prev = page > 1
    has_next = end < total_tasks

    return render_template(
        "task_list.html",
        tasks=paginated_tasks,
        page=page,
        has_prev=has_prev,
        has_next=has_next,
    )


@app.route("/update-status/<int:task_id>", methods=["POST"])
def update_status(task_id):
    """Update the status of the specified task."""
    new_status = request.form.get("status")
    if new_status not in ["Complete", "Not Complete"]:
        flash("Invalid task status.", "danger")
        return redirect(url_for("task_list"))

    tasks = load_tasks()
    found = False
    for task in tasks:
        if task.get("id") == task_id:
            task["status"] = new_status
            found = True
            break

    if not found:
        flash("Task not found.", "warning")
        return redirect(url_for("task_list"))

    save_tasks(tasks)
    flash("Task status updated successfully.", "success")
    return redirect(url_for("task_list", page=request.args.get("page", 1)))


if __name__ == "__main__":
    app.run(debug=True)
