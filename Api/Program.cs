using Api;
using ifi_projekt_oas.Api.Dtos;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddEndpointsApiExplorer(); //endpoints fuer swagger
builder.Services.AddSwaggerGen(); //swagger aktivieren
builder.Services.AddAntiforgery(); //brauchen wir das?

builder.Services.AddScoped<AiService>(); //addscoped: 1 instanz von aiservice pro request

var app = builder.Build(); //anwendung bauen

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}
app.UseAntiforgery();

List<ClientInfoDTO> clientInfo =[]; //list of Client Information DTOs

app.UseHttpsRedirection(); //https umleitung

//GET /client information
app.MapGet("/clientinfo", () => clientInfo); //gets all client information stored in list


app.MapPost("/analyse", async (AiService aiService, IFormFileCollection uploaded) =>
{
    return await aiService.ProcessImages(uploaded);
})
.DisableAntiforgery();


app.MapGet("/", () => "API läuft");
app.Run();