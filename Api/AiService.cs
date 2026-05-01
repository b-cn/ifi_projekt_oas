namespace Api;

public class AiService
{
   public async Task<IResult> ProcessImages(IFormFileCollection upload)
   {
      if (upload.Count != 2)
      {
         return Results.BadRequest("Zwei Fotos benötigt");
      }
      
      var results = new List<object>();
      
      foreach (IFormFile i in upload){
         results.Add(new
         {
            i.FileName
         });
      }
      
      return Results.Ok( new { Message = "erfolgreich", Files = results });
   }
}