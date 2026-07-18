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

   /// <summary>
   /// Startet das externe Python-Skript zur Bildklassifizierung, übergibt den Pfad des gespeicherten Bildes als Parameter
   /// </summary>
   /// <returns>ResponseDTO</returns>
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