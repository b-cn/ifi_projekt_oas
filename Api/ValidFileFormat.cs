using System.ComponentModel.DataAnnotations;
using System.Runtime.InteropServices;

namespace Api;

[AttributeUsage(AttributeTargets.Parameter)]
public sealed class ValidFile : ValidationAttribute
{
    private List<String> validFormats = [".jpg", ".jpeg", ".png"];
    private int fileSizeLimit = 10485760;

    protected override ValidationResult? IsValid(object? value, ValidationContext validationContext)
    {
        if (value is not IFormFile image)
        {
            return new ValidationResult("Der Wert muss ein IFormFile sein");
        }

        var fileExtension = Path.GetExtension(image.FileName).ToLower(); //to lower falls endung JPG ist
        Console.WriteLine(fileExtension);
        if (!validFormats.Any(x => fileExtension.Contains(x)))
        {

            return new ValidationResult("Gültige Formate: nur jpg, jpeg und png");
        }
        if (image.Length > fileSizeLimit)
        {
            return new ValidationResult("Dateigröße darf 10 MB nicht überschreiten");
        }
        return ValidationResult.Success;

    }
}
