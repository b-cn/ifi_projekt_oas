using System.ComponentModel.DataAnnotations;
using System.Runtime.InteropServices;

namespace Api;

[AttributeUsage(AttributeTargets.Parameter)]
public sealed class ValidFile : ValidationAttribute
{
    private List<String> validFormats = [".jpg", ".jpeg", ".png"];
    private int fileSizeLimit = 5242880;

    protected override ValidationResult? IsValid(object? value, ValidationContext validationContext)
    {
        /*         if (value is not IFormFileCollection imageCollection)
                {
                    return new ValidationResult("Value must be an IFormFileCollection");
                }

                if (imageCollection.Count != 2)
                {
                    return new ValidationResult("2 images required");
                }

                foreach (var image in imageCollection)
                {
                 var fileExtension = Path.GetExtension(image.FileName).ToLower(); //to lower falls endung JPG ist
                 Console.WriteLine(fileExtension);
                    if (!validFormats.Any(x=>fileExtension.Contains(x)))
                    {

                        return new ValidationResult("Accepted Formats: jpg, jpeg and png only");
                    }
                if(image.Length > fileSizeLimit)
                    {
                        return new ValidationResult("File size cannot exceed 5MB");
                    }
                }
                return ValidationResult.Success; */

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
            return new ValidationResult("Dateigröße darf 5 MB nicht überschreiten");
        }
        return ValidationResult.Success;

    }
}
