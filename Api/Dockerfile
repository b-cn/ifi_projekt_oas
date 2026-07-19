# stage 1: .net build
FROM mcr.microsoft.com/dotnet/sdk:10.0 AS build
WORKDIR /src
COPY Api/*.csproj ./Api/
RUN dotnet restore ./Api
COPY Api/ ./Api/
RUN dotnet publish ./Api -c Release -o /app

# stage 2: library kompilieren
FROM debian:bookworm-slim AS cpp-build
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake g++ libopencv-dev pkg-config \
    && rm -rf /var/lib/apt/lists/*
COPY segmentation/check_mask.cpp segmentation/mask_utils.h /segmentation/
RUN g++ -shared -fPIC -D"__declspec(x)=" \
    $(pkg-config --cflags opencv4) \
    -o /segmentation/libmask_utils.so \
    /segmentation/check_mask.cpp \
    $(pkg-config --libs opencv4)
# hier werden die Abhängigkeiten nach /libs kopiert, damit das finale image kleiner ist
RUN mkdir /libs && ldd /segmentation/libmask_utils.so | grep "=> /" | awk '{print $3}' | xargs -I '{}' cp -L '{}' /libs/

# stage 3: finales image
FROM mcr.microsoft.com/dotnet/aspnet:10.0
WORKDIR /app

RUN apt-get update && apt-get install -y --no-install-recommends \
    software-properties-common \
    && add-apt-repository ppa:deadsnakes/ppa \
    && apt-get update && apt-get install -y --no-install-recommends \
    python3.13 python3.13-venv python3-pip libgl1 libglib2.0-0 \
    && rm -rf /var/lib/apt/lists/*

RUN python3.13 -m venv /opt/venv
ENV PATH="/opt/venv/bin:$PATH"

RUN pip install --no-cache-dir torch torchvision --index-url https://download.pytorch.org/whl/cpu
COPY segmentation/requirements.txt /tmp/requirements.txt
RUN pip install --no-cache-dir -r /tmp/requirements.txt

COPY --from=cpp-build /segmentation/libmask_utils.so /segmentation/libmask_utils.so
COPY --from=cpp-build /libs/ /usr/lib/

COPY segmentation/ /segmentation/
RUN python -c "from ultralytics import YOLO; YOLO('yolov8l-seg.pt')" && \
    mv yolov8l-seg.pt /segmentation/yolov8l-seg.pt 2>/dev/null || true

COPY --from=build /app ./

ENV ASPNETCORE_URLS=http://+:5129
EXPOSE 5129
ENTRYPOINT ["dotnet", "Api.dll"]