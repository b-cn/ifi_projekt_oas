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
        console.log(JSON.stringify(result))
        positionBox.style.color = "red";
        positionBox.innerText = result.errors.Image[0];
        // return;
        throw new Error("Serverfehler");
      }
  
      const result = await response.json();
      positionBox.style.color = "green";
      positionBox.innerText = "Position: " + result.description;
  
      //finalBox.innerText = result.label.toString();
      finalBox.innerText = result.message;
    } catch (error) {
      finalBox.innerText = "Fehler bei der Analyse!";
      console.error(error);
    }
  };
});
