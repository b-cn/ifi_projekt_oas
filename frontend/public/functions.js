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

      const result = await response.json();

      if (!response.ok) {
        console.log(JSON.stringify(result))
        positionBox.style.color = "red";
        const error = result.errors?.Image?.[0] ?? result.detail;
        positionBox.innerText = error;
        return;
        throw new Error("Serverfehler");
      }
  
      if(result.label)
      {
        positionBox.style.color = "green";

      }else{
        positionBox.style.color = "red";

      }
      positionBox.innerText = "Position: " + result.description;
  
      finalBox.innerText = result.message;
    } catch (error) {
      finalBox.innerText = "Fehler";
      console.error(error);
    }
  };
});
