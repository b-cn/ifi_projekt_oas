document.addEventListener("DOMContentLoaded", function () {

    let input = document.getElementById("imageInput");
    let positionBox = document.getElementById("positionBox");
    let finalBox = document.getElementById("finalBox");

    let files = [];

    input.onchange = function () {

    files = Array.from(this.files);

    if (files.length === 0) return;

    const previewContainer = document.getElementById("previewContainer");

    previewContainer.innerHTML = "";

    files.forEach(file => {

        const img = document.createElement("img");

        img.src = URL.createObjectURL(file);

        previewContainer.appendChild(img);
    });
};

    window.startAnalyse = async function () {

        if (files.length === 0){
            alert("Bitte Bild auswählen!");
            return;
        }

        positionBox.innerText = "Analyse läuft...";
        finalBox.innerText = "";

        try {
            const formData = new FormData();
            files.forEach(file => {
            formData.append("images", file);
        });

            const response = await fetch("/upload", {
                method: "POST",
                body: formData
            });

            if (!response.ok) {
                throw new Error("Serverfehler");
            }

            const result = await response.json();

            positionBox.innerText = "Position: " + result.position;
            finalBox.innerText = result.fazit;

        } catch (error) {
            finalBox.innerText = "Fehler bei der Analyse!";
            console.error(error);
        }
    };
});