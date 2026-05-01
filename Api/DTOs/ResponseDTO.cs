namespace ifi_projekt_oas.Api.Dtos;

public record ResponseDTO(
    bool Result,
    double Confidence,
    string Comment
);