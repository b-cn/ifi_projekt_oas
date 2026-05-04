document.addEventListener("DOMContentLoaded", function () {

    let input = document.getElementById("imageInput");
    let preview = document.getElementById("preview");

    let cameraBtn = document.querySelector(".camera-btn");

    let file = null;

    let video = document.createElement("video");
    video.setAttribute("autoplay", true);
    video.style.width = "100%";
    video.style.marginTop = "10px";

    let snapBtn = document.createElement("button");
    snapBtn.innerText = "Foto machen";
    snapBtn.className = "btn-green";
    snapBtn.style.marginTop = "10px";

    let canvas = document.createElement("canvas");
    canvas.width = 320;
    canvas.height = 240;
    canvas.style.display = "none";

    let card = cameraBtn.closest(".card");

    cameraBtn.onclick = function () {

        if (!card.contains(video)) {
            card.appendChild(video);
            card.appendChild(snapBtn);
            card.appendChild(canvas);
        }

        navigator.mediaDevices.getUserMedia({ video: true })
            .then(stream => {
                video.srcObject = stream;
            })
            .catch(err => {
                alert("Kamera konnte nicht gestartet werden");
                console.error(err);
            });
    };

    snapBtn.addEventListener("click", () => {
        const context = canvas.getContext("2d");
        context.drawImage(video, 0, 0, 320, 240);

        canvas.toBlob(blob => {
            file = new File([blob], "camera.jpg", { type: "image/jpeg" });
            preview.src = URL.createObjectURL(file);
        }, "image/jpeg");
    });

    input.onchange = function () {
        file = this.files[0];
        if (!file) return;

        preview.src = URL.createObjectURL(file);
    };

    window.startAnalyse = function () {

        let positionBox = document.getElementById("positionBox");
        let ladungBox = document.getElementById("ladungBox");
        let finalBox = document.getElementById("finalBox");

        if (!file) {
            alert("Bitte Bild auswählen!");
            return;
        }

        positionBox.className = "result-item";
        ladungBox.className = "result-item";
        finalBox.className = "final-result";

        positionBox.innerText = "Analyse läuft...";
        ladungBox.innerText = "";
        finalBox.innerText = "";
    };
});