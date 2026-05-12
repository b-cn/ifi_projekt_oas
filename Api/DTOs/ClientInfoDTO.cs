namespace Api;

public record ClientInfoDTO(

    Guid Id,
    IFormFile Image
    //change to IFormFileCollection ImageCollection for multiple pictures

);
