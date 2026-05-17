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
        const invalidFileFormatResult = await response.json();
        console.log(JSON.stringify(invalidFileFormatResult))
        positionBox.style.color = "red";
        positionBox.innerText = invalidFileFormatResult.errors.Image[0];
        // return;
        throw new Error("Serverfehler");
      }
  
      const dtoResult = await response.json();

      if(dtoResult.label )
      {
        positionBox.style.color = "green";

      }else{
        positionBox.style.color = "red";

      }
      positionBox.style.color = "green";
      positionBox.innerText = "Position: " + dtoResult.description;
  
      //finalBox.innerText = dtoResult.label.toString();
      finalBox.innerText = dtoResult.message;
    } catch (error) {
      finalBox.innerText = "Fehler bei der Analyse!";
      console.error(error);
    }
  };
});
