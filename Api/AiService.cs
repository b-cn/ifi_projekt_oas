using ifi_projekt_oas.Api.Dtos;

namespace Api;

public class AiService
{
   public async Task<IResult> ProcessImages(IFormFile pic1, IFormFile pic2) 
   {
      // if (upload.Count != 2)
      // {
      //    return Results.BadRequest("Zwei Fotos benötigt");
      // }
      
      List<IFormFile> upload = new List<IFormFile>() { pic1, pic2 };
      
      //Bilder Speicherung 
      var path = Path.Combine(Directory.GetCurrentDirectory(), "images");// fuegt dem aktuellen Projektordner den Unterordner "images"
      
      //muss geprüft werden, damit der Ordner erstellt wird 
      if (!Directory.Exists(path))
      {
         Directory.CreateDirectory(path);
      }
      
      var savedImages = new List<String>(); //full path als string in der liste speichern


      foreach (var file in upload)
      {

         if (file.Length == 0)
         {
            Results.BadRequest("No file uploaded");
         }
         
         var fullPath = Path.Combine(path, file.FileName); //zunaechst den originalnamen behalten
         await using var fileStream = new FileStream(fullPath, FileMode.Create);
         await file.CopyToAsync(fileStream); //kopieren des uploads auf die Festplatte
          
         savedImages.Add(fullPath);
      }
      
      return Results.Ok(new ResponseDTO(
         Result: true,
         Confidence: 0.99
      ));
   }
}