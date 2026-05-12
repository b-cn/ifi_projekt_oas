using System.ComponentModel.DataAnnotations;

namespace Api;

public record ReceiveClientInfoDTO(
    [Required]
    [ValidFile]
    IFormFile Image
    //for multiple images : IFormFileCollection ImageCollection

);
