/*
 * dependencies problem
 * file wird isoliert ausgefuehrt und findet webapplication nicht
 * ueber terminal ins API Verzeichnis und mit dotnet run ausfuehren --> so wird die csproj beachtet
 * 
 */
 using ifi_projekt_oas.Api.Dtos;
 using Microsoft.AspNetCore.Http;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddEndpointsApiExplorer(); //endpoints fuer swagger
builder.Services.AddSwaggerGen(); //swagger aktivieren

var app = builder.Build(); //anwendung bauen

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}

List<ClientInfoDTO> clientInfo =[]; //list of Client Information DTOs

app.UseHttpsRedirection(); //https umleitung

//GET /client information
app.MapGet("/clientinfo", () => clientInfo); //gets all client information stored in list

// dummy post fuer bilder
app.MapPost("/uploadedImage", (IFormFile image) =>
{
    return Results.Ok(new
    {
        image.FileName,
        image.Length
    });
})
.DisableAntiforgery();

app.MapGet("/", () => "API läuft");
app.Run();