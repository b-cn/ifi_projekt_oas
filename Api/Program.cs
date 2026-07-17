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
    });
builder.Services.AddAntiforgery();
builder.Services.AddValidation();

builder.Services.AddScoped<AiService>();

var app = builder.Build();

app.UseCors("AllowAll");

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}
app.UseAntiforgery();

app.UseHttpsRedirection();

app.MapPost("/analyse", async (AiService aiService, [FromForm] ReceiveClientInfoDTO image) =>
    {
        try
        {
            var clientInfo = new ClientInfoDTO(
                Guid.NewGuid(),
                image.Image
            );
            return await aiService.ProcessImages(clientInfo);
        }
        catch (Exception e)
        {
            return Results.Problem(detail: e.Message, statusCode: 500);
        }
    })
    .DisableAntiforgery();


app.MapGet("/", () => "API läuft");
app.Run();