FROM alpine:latest

# Install build tools
RUN apk add --no-cache gcc make musl-dev

# Set working directory
WORKDIR /app

# Copy project files
COPY . .

# Build the OpenOS prototype
RUN make clean && make

# Run the OpenOS prototype
CMD ["./bin/openos"]
