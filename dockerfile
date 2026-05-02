FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake

WORKDIR /app

COPY main.cpp .
COPY error/ error/
COPY parser/ parser/
COPY scanner/ scanner/
COPY sourceCodeDriver/ sourceCodeDriver/
COPY CodeExamples/ /app/examples/
COPY CMakeLists.txt .

RUN mkdir -p build && cd build && \
    cmake .. && \
    make

WORKDIR /app/build

ENTRYPOINT ["./Compiler"]