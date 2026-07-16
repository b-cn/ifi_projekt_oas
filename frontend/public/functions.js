document.addEventListener("DOMContentLoaded", function () {
  let input = document.getElementById("imageInput");
  let preview = document.getElementById("preview");
  let positionBox = document.getElementById("positionBox");
  let finalBox = document.getElementById("finalBox");

  let file = null;

  input.onchange = function () {
    file = this.files[0];

    if (!file) return;

    preview.src = URL.createObjectURL(file);
  };

  window.startAnalyse = async function () {
    if (!file) {
      alert("Bitte Bild auswählen!");
      return;
    }

    positionBox.innerText = "Analyse läuft...";
    finalBox.innerText = "";

    try {
      const formData = new FormData();
      formData.append("image", file);

      const response = await fetch("/upload", {
        method: "POST",
        body: formData,
      });

      if (!response.ok) {
        const result = await response.json();

        const error =
          result.error ??
          result.errors?.Image?.[0] ??
          result.detail ??
          "Fehler";

        positionBox.style.color = "red";
        positionBox.innerText = "Analyse fehlgeschlagen";

        finalBox.style.color = "red";
        finalBox.innerText = error;

        return;
      }

      const dtoResult = await response.json();

      if (dtoResult.label) {
        positionBox.style.color = "green";
      } else {
        positionBox.style.color = "red";
      }
      positionBox.innerText = "Position: " + dtoResult.description;

      //finalBox.innerText = dtoResult.label.toString();
      finalBox.innerText = dtoResult.message;
    } catch (error) {
      console.error(error);

      finalBox.style.color = "red";
      finalBox.innerText = error.message;
    }
  };
});
