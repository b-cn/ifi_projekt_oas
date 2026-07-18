using Microsoft.AspNetCore.Mvc;

namespace Api;

public static class AnalyseEndpoint
{
   /// <summary>
   /// Definiert den Endpunkt für die Bildanalyse. Der Endpunkt akzeptiert POST-Anfragen mit einem Bild, das analysiert werden soll. Das Bild wird mit einer in ClientInfoDTO definierten ID versehen und an den AI-Service zur Analyse übergeben.
   /// </summary>
   /// <param name="app">WebApplication-Instanz</param>
   /// <returns>Rückgabe von ProcessImages</returns>
   public static void MapAnalyseEndpoint(this WebApplication app)
   {
      app.MapPost("/analyse", async ([FromForm] ReceiveClientInfoDTO image) =>
         {
            var clientInfo = new ClientInfoDTO(
               Guid.NewGuid(),
               image.Image
            );
            return await ProcessImages(clientInfo, new AiService());
         })
         .DisableAntiforgery();
   }

   /// <summary>
   /// Verarbeitet das hochgeladene Bild, speichert es temporär, ruft den AI-Service zur Analyse auf und gibt das Ergebnis zurück. Nach der Analyse wird das Bild gelöscht.
   /// </summary>
   /// <param name="aiService">Instanz des AI-Service</param>
   /// <param name="upload">ClientInfoDTO mit bild und ID</param>  
   /// <returns>Ergebnis der Analyse oder Fehler im JSON-Format</returns>
   private static async Task<IResult> ProcessImages(ClientInfoDTO upload, AiService aiService)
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

         var verdict = await aiService.AnalysePosition(fullPath);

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
}