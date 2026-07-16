using Api;
using Microsoft.AspNetCore.Mvc;
using Microsoft.OpenApi;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddCors(options =>
{
    options.AddPolicy("AllowAll", policy => policy.
        AllowAnyOrigin().AllowAnyMethod().AllowAnyHeader());
});

builder.Services.AddEndpointsApiExplorer(); //endpoints fuer swagger
builder.Services.AddSwaggerGen(options =>
    {
        options.SwaggerDoc("v1", new OpenApiInfo { Title = "API KI-Bildanalyse", Version = "v1.0" });
    }); //swagger aktivieren
builder.Services.AddAntiforgery();
builder.Services.AddValidation();

builder.Services.AddScoped<AiService>(); //addscoped: 1 instanz von aiservice pro request

var app = builder.Build(); //anwendung bauen

app.UseCors("AllowAll");

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}
app.UseAntiforgery();

app.UseHttpsRedirection(); //https umleitung

/*
Dieser POST-Endpunkt nimmt ein Bild über ein Formularfeld entgegen und startet die
Bildanalyse. Das hochgeladene Bild wird in ein ClientInfoDTO umgewandelt, wobei zusätzlich
eine eindeutige ID für den aktuellen Request erzeugt wird. Anschließend wird das Bild an den
AiService weitergegeben, der die Datei speichert und die eigentliche KI-Analyse ausführt.
*/
app.MapPost("/analyse", async (AiService aiService, [FromForm] ReceiveClientInfoDTO image) =>
{
    var clientInfo = new ClientInfoDTO(
    Guid.NewGuid(),
    image.Image
);
    return await aiService.ProcessImages(clientInfo);
})
.DisableAntiforgery();


app.MapGet("/", () => "API läuft");
app.Run();