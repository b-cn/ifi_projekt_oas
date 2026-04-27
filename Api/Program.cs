/*
 * dependencies problem
 * file wird isoliert ausgefuehrt und findet webapplication nicht
 * ueber terminal ins API Verzeichnis und mit dotnet run ausfuehren --> so wird die csproj beachtet
 * 
 */
var builder = WebApplication.CreateBuilder(args); 

builder.Services.AddEndpointsApiExplorer(); //endpoints fuer swagger
builder.Services.AddSwaggerGen(); //swagger aktivieren

var app = builder.Build(); //anwendung bauen

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}

List images =[]; //list of images #for testing

app.UseHttpsRedirection(); //https umleitung

//GET /image result
app.MapGet("/imageresult", () => images); //gets all images in list

app.MapGet("/", () => "API läuft");
app.Run();