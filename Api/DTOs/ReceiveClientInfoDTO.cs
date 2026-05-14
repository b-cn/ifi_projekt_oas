using System.ComponentModel.DataAnnotations;

namespace Api;

public record ReceiveClientInfoDTO(
    [Required]
    [ValidFile]
    IFormFile Image

);
