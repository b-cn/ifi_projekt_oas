namespace Api;

using System.Diagnostics;
using System.Text.Json;
using System.Text.Json.Serialization;

public class AiService
{
   private string CheckOsForPythonCommand()
   {
      return OperatingSystem.IsMacOS() ? "python3" : "python";
   }

   /*
   Diese Methode startet das externe Python-Skript zur Bildsegmentierung und übergibt den Pfad
   des gespeicherten Bildes als Parameter. Die Ausgabe des Skripts wird gelesen, wobei nur die
   letzte Zeile als JSON-Ergebnis ausgewertet wird, da vorher zusätzliche Konsolenausgaben
   entstehen können. Anschließend wird das Ergebnis in eine verständliche Antwort für das
   Frontend umgewandelt.
   */

   public async Task<ResponseDTO> AnalysePosition(string imagePath)
   {
      try
      {
         string script = "../segmentation/segment.py";

         if (!File.Exists(script))
         {
            throw new FileNotFoundException("segment.py nicht gefunden");
         }

         var startInfo = new ProcessStartInfo()
         {
            FileName = CheckOsForPythonCommand(),
            Arguments = script + " " + imagePath,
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
            if (!string.IsNullOrEmpty(err))
            {
               try
               {
                  var errorResult = JsonSerializer.Deserialize<ErrorResult>(err);
                  throw new InvalidOperationException(errorResult?.ErrorMessage ?? err);
               }
               catch (JsonException)
               {
                  // falls error kein JSON ist
                  throw new InvalidOperationException(err);
               }
            }
            else if (!string.IsNullOrEmpty(output))
            {
               throw new InvalidOperationException(output);
            }
         }

         // nur die letzte Zeile der Ausgabe als json (beim yolo-download können unerwartete konsolenausgaben auftrete)
         var lines = output.Split('\n', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
         var lastLine = lines.LastOrDefault() ?? string.Empty;

         var analysisResult = JsonSerializer.Deserialize<AiResult>(lastLine) ?? throw new InvalidOperationException("Ungültige Ausgabe");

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
         throw new Exception(e.Message);
      }

   }

   private record AiResult(
      [property: JsonPropertyName("result")] bool Label
   );

   private record ErrorResult(
      [property: JsonPropertyName("error")] String ErrorMessage
   );

}