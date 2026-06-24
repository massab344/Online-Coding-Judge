FROM alpine:latest

# Install g++ and make
RUN apk add --no-cache g++ make

# Create app directory
WORKDIR /app

# Copy all source files
COPY . .

# Build the application
RUN make

# Expose the port the app runs on
EXPOSE 8080

# Command to run the application
CMD ["./judge"]
