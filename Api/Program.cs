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

// app.UseCors(policy => policy
//     .AllowAnyOrigin()
//     .AllowAnyMethod()
//     .AllowAnyHeader());

List<ClientInfoDTO> clientInfo =[]; //list of Client Information DTOs

app.UseHttpsRedirection(); //https umleitung

//GET /client information
app.MapGet("/clientinfo", () => clientInfo); //gets all client information stored in list


app.MapPost("/analyse", async (AiService aiService, [FromForm]ReceiveClientInfoDTO image) =>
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