using System.Diagnostics;
using System.Text.Json;
using System.Text.Json.Serialization;

namespace Api;

public class AiService
{
   private string CheckOsForPythonCommand()
   {
      return OperatingSystem.IsMacOS() ? "python3" : "python";
   }

   public async Task<IResult> ProcessImages(ClientInfoDTO upload)
   {
      try
      {
         var path = Path.Combine(Directory.GetCurrentDirectory(), "images");

         if (!Directory.Exists(path))
         {
            Directory.CreateDirectory(path);
         }

         Console.WriteLine($"die ID des aktuellen Requests: {upload.Id}");

         var fileName = $"{upload.Id}_{upload.Image.FileName}";

         var fullPath = Path.Combine(path, fileName);

         await using (var fileStream = new FileStream(fullPath, FileMode.Create))
         {
            await upload.Image.CopyToAsync(fileStream);
            await fileStream.FlushAsync();
         }

         var verdict = await AnalysePosition(fullPath);

         return Results.Ok(verdict);
      }
      catch (Exception e)
      {
         return Results.Json(
            new { error = e.Message },
            statusCode: StatusCodes.Status422UnprocessableEntity
         );
      }
   }

   /*
   Diese Methode startet das externe Python-Skript zur Bildanalyse und übergibt den Pfad des
   zuvor gespeicherten Bildes als Parameter. Die Ausgabe des Python-Skripts wird aus der
   Standardausgabe gelesen und als JSON in ein AiResult-Objekt umgewandelt. Abhängig vom
   erkannten Ergebnis wird anschließend eine verständliche Antwort für das Frontend erzeugt.
   Fehler aus dem Python-Prozess oder ungültige Ausgaben werden als Exception weitergegeben.
   */
   public async Task<ResponseDTO> AnalysePosition(string imagePath)
   {
      try
      {
         string pyFileName = CheckOsForPythonCommand();

         var scriptPath = "../classification/predict.py";

         if (!File.Exists(scriptPath))
         {
            throw new FileNotFoundException("predict.py wurde nicht gefunden");
         }

         var startInfo = new ProcessStartInfo()
         {
            FileName = pyFileName,
            Arguments = $"{scriptPath} \"{imagePath}\"",
            UseShellExecute = false,
            RedirectStandardOutput = true,
            RedirectStandardError = true,
            CreateNoWindow = true
         };

         using var process = new Process();
         process.StartInfo = startInfo;

         process.Start();

         var outputTask = process.StandardOutput.ReadToEndAsync();
         var errTask = process.StandardError.ReadToEndAsync();

         await process.WaitForExitAsync();

         var output = await outputTask;
         var err = await errTask;

         if (process.ExitCode != 0)
         {
            string errorMessage = "Unbekannter Fehler bei der KI-Analyse";

            if (!string.IsNullOrWhiteSpace(err))
            {
               try
               {
                  var errorResult = JsonSerializer.Deserialize<ErrorResult>(err.Trim());
                  errorMessage = errorResult?.ErrorMessage ?? err.Trim();
               }
               catch (JsonException)
               {
                  errorMessage = err.Trim();
               }
            }

            throw new InvalidOperationException(errorMessage);
         }

         var analysisResult = JsonSerializer.Deserialize<AiResult>(output)
            ?? throw new InvalidOperationException("Ungültige Ausgabe");

         string message;
         string description;

         if (analysisResult.Label)
         {
            message = "Der LKW wurde korrekt geparkt!";
            description = "Ok";
         }
         else
         {
            message = "Der LKW ist nicht korrekt geparkt, bitte umparken!";
            description = "Inkorrekt";
         }

         return new ResponseDTO(
            analysisResult.Label,
            description,
            message
         );
      }
      catch (Exception e)
      {
         throw new Exception("Fehler: " + e.Message);
      }
   }

   private record AiResult(
      [property: JsonPropertyName("result")] bool Label
   );

   private record ErrorResult(
      [property: JsonPropertyName("error")] string ErrorMessage
   );
}