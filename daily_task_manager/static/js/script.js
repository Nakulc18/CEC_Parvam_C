document.addEventListener("DOMContentLoaded", function () {
  addFormValidation();
});

function addFormValidation() {
  const forms = [
    document.getElementById("register-form"),
    document.getElementById("task-form"),
  ];

  forms.forEach((form) => {
    if (!form) {
      return;
    }

    form.addEventListener("submit", function (event) {
      if (!form.checkValidity()) {
        event.preventDefault();
        event.stopPropagation();
      }

      form.classList.add("was-validated");
    });
  });
}

function confirmStatusChange(form) {
  const status = form.querySelector("input[name='status']").value;
  return confirm(`Are you sure you want to mark this task as ${status}?`);
}
