using ifi_projekt_oas.Api.Dtos;

namespace Api;

public class AiService
{
   public async Task<IResult> ProcessImages(IFormFileCollection upload) // fuegt dem aktuellen Projektordner den Unterordner "images"
   {
      if (upload.Count != 2)
      {
         return Results.BadRequest("Zwei Fotos benötigt");
      }
      
      //Bilder Speicherung 
      var path = Path.Combine(Directory.GetCurrentDirectory(), "images");
      
      //muss geprüft werden, damit der Ordner erstellt wird 
      if (!Directory.Exists(path))
      {
         Directory.CreateDirectory(path);
      }
      
      var savedImages = new List<String>(); //full path als string in der liste speichern


      foreach (var file in upload)
      {
         var fullPath = Path.Combine(path, file.FileName); //zunaechst den originalnamen behalten
         await using var fileStream = new FileStream(fullPath, FileMode.Create);
         await file.CopyToAsync(fileStream); //kopieren des uploads auf die Festplatte
          
         savedImages.Add(fullPath);
      }
      
      // var results = new List<object>();
      //
      // foreach (IFormFile i in upload){
      //    results.Add(new
      //    {
      //       i.FileName
      //    });
      // }

      return Results.Ok(new ResponseDTO(
         Result: true,
         Confidence: 0.99
      ));
   }
}