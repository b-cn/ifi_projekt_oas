using Api;
using ifi_projekt_oas.Api.Dtos;
using Microsoft.OpenApi;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddEndpointsApiExplorer(); //endpoints fuer swagger
builder.Services.AddSwaggerGen(options =>
{
    options.SwaggerDoc("v1", new OpenApiInfo { Title = "API Bildanalyse", Version = "v1.0" });
}); 

builder.Services.AddAntiforgery();

builder.Services.AddScoped<AiService>(); //addscoped: 1 instanz von aiservice pro request

var app = builder.Build(); //anwendung bauen

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}
app.UseAntiforgery();

List<ClientInfoDTO> clientInfo = []; //list of Client Information DTOs

app.UseHttpsRedirection(); //https umleitung

//GET /client information
app.MapGet("/clientinfo", () => clientInfo); //gets all client information stored in list


app.MapPost("/analyse", async (AiService aiService, IFormFile pic1, IFormFile pic2) =>
{
    return await aiService.ProcessImages(pic1, pic2);
})
.DisableAntiforgery();

app.MapSwagger();

app.MapGet("/", () => "API läuft");
app.Run();