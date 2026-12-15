#include <iostream>
#include <vector>
#include <stdint.h>
#include <string>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <tuple>
#include "bmp_decode.h"

using namespace std;

struct Header{
    char magic[2];
    uint32_t size;
    uint32_t _;
    uint32_t offset;
};

namespace {
bool read_u16_le(ifstream &file, uint16_t &out){
    unsigned char buf[2];
    file.read(reinterpret_cast<char*>(buf), sizeof(buf));
    if(!file)
        return false;
    out = static_cast<uint16_t>(buf[0]) | (static_cast<uint16_t>(buf[1]) << 8);
    return true;
}

bool read_u32_le(ifstream &file, uint32_t &out){
    unsigned char buf[4];
    file.read(reinterpret_cast<char*>(buf), sizeof(buf));
    if(!file)
        return false;
    out = static_cast<uint32_t>(buf[0])
        | (static_cast<uint32_t>(buf[1]) << 8)
        | (static_cast<uint32_t>(buf[2]) << 16)
        | (static_cast<uint32_t>(buf[3]) << 24);
    return true;
}
}

bool read_header(ifstream &file, Header &h){
    file.seekg(0x0, ios::beg);
    file.read(h.magic, 2);
    if(!file)
        return false;
    return read_u32_le(file, h.size)
        && read_u32_le(file, h._)
        && read_u32_le(file, h.offset);
}

pair<uint32_t, uint32_t> get_size(ifstream &file){
    pair<uint32_t, uint32_t> res{0, 0};
    file.seekg(0x12, ios::beg);
    read_u32_le(file, res.first);
    read_u32_le(file, res.second);
    return res;
}

vector<vector<Pixel>> get_data(ifstream &file, Header &h){
    uint32_t width, height;
    tie(width, height) = get_size(file);
    vector<vector<Pixel>> ret(height, vector<Pixel>(width));
    file.seekg(h.offset, ios::beg);

    unsigned char px[3];
    int offset = (4 - (width * 3) % 4) % 4;
    for(int r = height-1;r >= 0; r--){
        for(int c = 0;c < (int) width; c++){
            file.read(reinterpret_cast<char*>(px), sizeof(px));
            ret[r][c] = {px[2], px[1], px[0]};
        }
        file.seekg(offset, ios::cur);
    }

    return ret;
}

bool check_img(ifstream &file, Header &h){
    if(strncmp(h.magic, "BM", 2)){
        cerr << "Unsupported file format, please use .bmp" << endl;
        return 1;
    }

    uint16_t bpp = 0;
    file.seekg(0x1c, ios::beg);
    if(!read_u16_le(file, bpp) || bpp != 24){
        cerr << "Unsupported bits per pixel, please use " << std::dec << 24 << endl;
        return 1;
    }

    return 0;
}

expected<vector<vector<Pixel>>, unsigned> read_bmp(string filename){
    ifstream img(filename, ios::binary);
    if(!img.is_open()){
        cerr << "Can not open file: " << filename << endl;
        return std::unexpected(1);
    }

    Header head;
    if(!read_header(img, head)){
        cerr << "Error in parsing header" << endl;
        return std::unexpected(2);
    }

    if(check_img(img, head))
        return std::unexpected(3);

    uint32_t width, height;
    tie(width, height) = get_size(img);

    vector<vector<Pixel>> px = get_data(img, head);
    img.close();
    return px;
}
