using Api;
using Microsoft.OpenApi;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddCors(options =>
{
    options.AddPolicy("AllowAll", policy => policy.
        AllowAnyOrigin().AllowAnyMethod().AllowAnyHeader());
});

builder.Services.AddEndpointsApiExplorer();
builder.Services.AddSwaggerGen(options =>
    {
        options.SwaggerDoc("v1", new OpenApiInfo { Title = "API KI-Bildanalyse", Version = "v1.0" });
    });
builder.Services.AddAntiforgery();
builder.Services.AddValidation();

/*
Der AiService wird als Singleton registriert, sodass dieselbe Instanz während der gesamten
Laufzeit der Anwendung verwendet wird. Da der Service keine request-spezifischen Daten
speichert, kann er für die Bildanalyse wiederverwendet werden.
*/
builder.Services.AddSingleton<AiService>();

var app = builder.Build();

app.UseCors("AllowAll");

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}
app.UseAntiforgery();

app.UseHttpsRedirection();

/*
Hier wird der Analyse-Endpunkt der API registriert. Über diesen Endpunkt wird später das
hochgeladene Bild entgegengenommen und an den AiService weitergeleitet, der die
Bildsegmentierung mit dem Python-Skript ausführt.
*/
app.MapAnalyseEndpoint();

app.MapGet("/", () => "API läuft");
app.Run();