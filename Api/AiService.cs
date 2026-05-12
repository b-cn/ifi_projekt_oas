using System.Diagnostics;
using System.Text.Json;
using System.Text.Json.Serialization;
using Microsoft.AspNetCore.Http.HttpResults;

namespace Api;

public class AiService
{
   public async Task<IResult> ProcessImages(ClientInfoDTO upload) 
   {
      // if (upload.Count != 2)
      // {
      //    return Results.BadRequest("Zwei Fotos benötigt");
      // }
      
      //Bilder Speicherung 
      var path = Path.Combine(Directory.GetCurrentDirectory(), "images");// fuegt dem aktuellen Projektordner den Unterordner "images"
      if (!Directory.Exists(path))
      {
         Directory.CreateDirectory(path);
      }
      
/*       //content type validierung 
         var fileExtension = Path.GetExtension(upload.FileName).ToLower(); //to lower falls endung JPG ist

         if (fileExtension != ".jpg" && fileExtension != ".jpeg" && fileExtension != ".png")
         {
            return Results.BadRequest("nur jpg,jpeg und png erlaubt");
         }
      
      
      // id generierung fuer bilder  
      Guid idOfRequest = Guid.NewGuid();
      Console.WriteLine($"die ID des aktuellen Requests: {idOfRequest}");
       */

         Console.WriteLine($"die ID des aktuellen Requests: {upload.Id}");
     
         var fileName = $"{upload.Id}_{upload.Image.FileName}";
         
         var fullPath = Path.Combine(path, fileName); //zunaechst den originalnamen behalten

         //await using var fileStream = new FileStream(fullPath, FileMode.Create);
         //await upload.CopyToAsync(fileStream); //kopieren des uploads auf die Festplatte
      await using (var fileStream = new FileStream(fullPath, FileMode.Create))
      {
         await upload.Image.CopyToAsync(fileStream);
         await fileStream.FlushAsync();
      }



      // return Results.Ok(new 
      // {
      //    position = "gut",
      //    fazit = "erfolgreich"
      // });

      var verdict = await AnalysePosition(fullPath); 
      return Results.Ok(verdict);
   }
   
   public async Task<ResponseDTO> AnalysePosition(string imagePath)
   {
      var startInfo = new ProcessStartInfo()
      {
         FileName = "python",
         Arguments = $"../app/predict.py \"{imagePath}\"",
         UseShellExecute = false,
         RedirectStandardOutput = true,
         RedirectStandardError = true,
         CreateNoWindow = true
      };
      
      using var process = new Process();
      process.StartInfo = startInfo;
      try
      {
         process.Start();
         var outputTask = process.StandardOutput.ReadToEndAsync();
         var errTask = process.StandardError.ReadToEndAsync();

         await process.WaitForExitAsync();
         var output = await outputTask;
         var err = await errTask;

         if (process.ExitCode != 0)
         {
            throw new InvalidOperationException("Fehler: " + err);
         }

         var result = JsonSerializer.Deserialize<AiResult>(output) ?? throw new InvalidOperationException("Ungültige Ausgabe");
         return new ResponseDTO(result.Label);
      }
      catch(Exception e)
      {
         throw new Exception("Fehler: " + e.Message);
      }

   }
   
   private record AiResult(
      [property: JsonPropertyName("result")] bool Label
      //[property: JsonPropertyName("confidence")] double Confidence
   );
}
   
