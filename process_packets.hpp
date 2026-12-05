

#include <vector>
#include <string>
#include <fstream>
#include <print>
#include <map>
#include <utility>
#include <cassert>
#include <algorithm>
std::vector<std::string> process_packets(std::string filename){
std::ifstream file(filename, std::ios::binary);//fstream
std::map<std::pair<std::string, std::string>, // connection key
std::map<int, std::string>//seq no and message
> map_messages;
std::pair<std::string, std::string> connection;


if (!file)
    throw std::runtime_error("Cannot open binary file");
// Create a buffer for one packet
// Create a vector of 128 integers
// packet size is 128 with all 0s
int packet_size{128};
// read 128 bytes into a packet
std::vector<int> packet;
packet.resize(packet_size);
// Read one byte at a time
for (int i{0}; i<packet_size; i++){
    // Read a byte from the binary file
    int byte = file.get();
    // Check whether reading failed.
    if (byte == EOF)
        throw std::runtime_error("Incomplete packet");
    packet[i] = byte; // Store the byte in the vector
}
std::string source = std::format("{}.{}.{}.{}",
packet[0], packet[1], packet[2], packet[3]);

std::string destination = std::format("{}.{}.{}.{}",
packet[4], packet[5], packet[6], packet[7]);

std::println("Source IP Address: {}", source);
std::println("Destination IP Address: {}",destination);
// Extract the sequence number from two bytes
// Two bytes are combined using base 256: high_byte * 256 + low_byte
// as in decimal (base 10), two digits are combined as:
// 4 * 10 + 5 = 45
// Each byte has 256 possible values (0-255), since 2^8 = 256
int sequence = packet[8] * 256 + packet[9];
std::println("Sequence No: {}", sequence);

for(int i{10}; i<128; i++){
    if (packet[i] == 0)
        break;
    std::print("{}", static_cast<char>(packet[i]));
}
std::println();
std::println("\nAll Packets");
file.clear();
file.seekg(0); // Move file position to beginning

while(file.peek() != EOF){
    std::vector<int> packet;
    packet.resize(packet_size);
        // Read one byte at a time
        for (int i{0}; i<packet_size; i++){
            int byte = file.get();//Read byte from binary file
            if (byte == EOF)
                throw std::runtime_error("Incomplete packet");
            packet[i] = byte; // Store the byte in the vector
        }
// Construct the source IP address
std::string source = std::format("{}.{}.{}.{}",
packet[0], packet[1], packet[2], packet[3]);

// Construct the destination IP address
std::string destination = std::format("{}.{}.{}.{}",
packet[4], packet[5], packet[6], packet[7]);

std::print("{} -> {}", source, destination);

int sequence = packet[8] * 256 + packet[9];

std::print(" Sequence No: {}", sequence);
std::string message;

for(int i{10}; i<128; i++){
    if (packet[i] == 0)
        break;
    message += static_cast<char>(packet[i]);
}
std::println(" Message: {}", message);

connection = {source, destination};

map_messages.insert({connection, {}});
map_messages.at(connection).insert({sequence, message});
}

// Now we know how to process all packets
// We can group packets based on connection pair which is source ip address, destination ip address, and sequence no
// We create nested maps outer map should have key as connection which is 
// source IP and destination IP and value is inner map which will have sequence number as key and message as value


std::string temp_source;
std::string temp_destination;
std::vector<std::string> messages;

for(auto const &connection : map_messages){
    temp_source = connection.first.first;
    temp_destination = connection.first.second;
    std::string temp_message;

    for(auto const &payload : connection.second)
        temp_message += payload.second;

    std::string output = std::format("{} -> {}: {}", temp_source, temp_destination, temp_message);
    messages.push_back(output);
}
// TO DO: Store all messages in this map
// TO Do: Create a vector to store reconstructed messages

// Traverse all connections and Extract the connection and inner map
// Extract source and destination IP addresses
// Create an empty string for the complete message
// Traverse packets in sequence number order
// std::string result = std::format("{} -> {}: {}",
// source_ip, destination_ip, complete_message);
// insert the result in the vector messages
// Return all reconstructed messages.

return messages;
}
