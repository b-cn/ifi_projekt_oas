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
      //Speicherung der Bilder 
      var path = Path.Combine(Directory.GetCurrentDirectory(), "images");// fuegt dem aktuellen Projektordner den Unterordner "images"
      if (!Directory.Exists(path))
      {
         Directory.CreateDirectory(path);
      }

      Console.WriteLine($"die ID des aktuellen Requests: {upload.Id}");

      var fileName = $"{upload.Id}_{upload.Image.FileName}";

      var fullPath = Path.Combine(path, fileName); //originalnamen behalten

      await using (var fileStream = new FileStream(fullPath, FileMode.Create))
      {
         await upload.Image.CopyToAsync(fileStream);
         await fileStream.FlushAsync(); //stellt sicher, dass die Datei vollständig geschrieben ist, bevor die KI Verarbeitung startet
      }

      var verdict = await AnalysePosition(fullPath);
      return Results.Ok(verdict);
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
      string pyFileName = CheckOsForPythonCommand();

      var startInfo = new ProcessStartInfo()
      {
         FileName = pyFileName,
         Arguments = $"../classification/predict.py \"{imagePath}\"",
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

         var analysisResult = JsonSerializer.Deserialize<AiResult>(output) ?? throw new InvalidOperationException("Ungültige Ausgabe");

         //Abghaengig von dem boolean werden unterschiedliche strings erscheinen bzw. an das Frotend weiter geleitet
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
   //[property: JsonPropertyName("confidence")] double Confidence
   );

}

