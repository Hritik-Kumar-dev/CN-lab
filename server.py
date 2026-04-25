import socket

# Create socket
server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# Bind to host and port
host = '127.0.0.1'
port = 12345
server_socket.bind((host, port))

# Listen for connections
server_socket.listen(5)
print("Server is listening...")

# Accept connection
conn, addr = server_socket.accept()
print("Connected to:", addr)

while True:
    data = conn.recv(1024).decode()
    if not data:
        break

    print("Client:", data)

    message = input("Enter reply: ")
    conn.send(message.encode())

conn.close()
server_socket.close()