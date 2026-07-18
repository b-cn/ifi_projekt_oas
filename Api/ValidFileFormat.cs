using System.ComponentModel.DataAnnotations;

namespace Api;

/// <summary>
/// Dieses Validierungsattribut prüft, ob eine hochgeladene Datei ein gültiges Bild ist. Prüft Typ, Dateigröße, Endung und Signatur.
/// </summary>
[AttributeUsage(AttributeTargets.Parameter)]
public sealed class ValidFile : ValidationAttribute
{
    private List<String> validFormats = [".jpg", ".jpeg", ".png"];
    private int fileSizeLimit = 10485760;

    private List<byte[]> validSignatures = new List<byte[]>
    {
        new byte[] { 0xFF, 0xD8, 0xFF }, //jpeg
        new byte[] { 0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A } //png
    };

    /*
    Diese Methode validiert die hochgeladene Bilddatei. Sie prüft Typ, Dateigröße, erlaubte
    Endung und vergleicht die ersten Bytes der Datei mit bekannten JPG- und PNG-Signaturen,
    um falsch umbenannte Dateien zu erkennen.
    */

    protected override ValidationResult? IsValid(object? value, ValidationContext validationContext)
    {
        if (value is not IFormFile image)
        {
            return new ValidationResult("Der Wert muss ein IFormFile sein");
        }

        if (image.Length == 0)
        {
            return new ValidationResult("Die Datei ist leer.");
        }

        var fileExtension = Path.GetExtension(image.FileName).ToLower();

        if (!validFormats.Any(x => fileExtension.Contains(x)))
        {

            return new ValidationResult("Ungültiges Dateiformat. Erlaubte Formate: JPG, JPEG, PNG.");
        }

        if (image.Length > fileSizeLimit)
        {
            return new ValidationResult("Die Datei ist zu groß. Maximum: 10 MB.");
        }

        byte[] headerBytes = new byte[8];
        using (var stream = image.OpenReadStream())
        {
            stream.ReadExactly(headerBytes, 0, 8);
        }

        bool isValidSignature =
            validSignatures.Any(signature => headerBytes.Take(signature.Length).SequenceEqual(signature));

        if (!isValidSignature)
        {
            return new ValidationResult("Ungültiges Dateiformat. Erlaubte Formate: JPG, PNG.");
        }

        return ValidationResult.Success;

    }
}
