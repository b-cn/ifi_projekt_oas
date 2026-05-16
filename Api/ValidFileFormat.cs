using System.ComponentModel.DataAnnotations;
using System.Runtime.InteropServices;

namespace Api;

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

    protected override ValidationResult? IsValid(object? value, ValidationContext validationContext)
    {
        if (value is not IFormFile image)
        {
            return new ValidationResult("Der Wert muss ein IFormFile sein");
        }
        
        if (image.Length == 0)
        {
            return new ValidationResult("Die Datei ist leer");
        }

        var fileExtension = Path.GetExtension(image.FileName).ToLower(); 
        //Console.WriteLine(fileExtension);
        if (!validFormats.Any(x => fileExtension.Contains(x)))
        {

            return new ValidationResult("Gültige Formate: nur jpg, jpeg und png");
        }
        if (image.Length > fileSizeLimit)
        {
            return new ValidationResult("Dateigröße darf 10 MB nicht überschreiten");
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
            return new ValidationResult("Das Dateiformat wird nicht unterstützt.");
        } 
        
        return ValidationResult.Success;

    }
}
