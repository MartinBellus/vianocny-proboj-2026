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

struct __attribute__((packed)) Header{
    char magic[2];
    uint32_t size;
    uint32_t _;
    uint32_t offset;
};

struct __attribute__((packed)) int_Pixel{
    uint8_t B, G, R;
};

template<typename T>
union __attribute__((packed)) raw{
    char c[sizeof(T)];
    T s;
};

bool read_header(ifstream &file, Header &h){
    file.seekg(0x0, ios::beg);
    raw<Header> buf;
    file.read(buf.c, sizeof(buf));
    if(!file)
        return false;
    h = buf.s;
    return true;
}

pair<uint32_t, uint32_t> get_size(ifstream &file){
    pair<uint32_t, uint32_t> res;
    raw<uint32_t> buf;
    file.seekg(0x12, ios::beg);
    file.read(buf.c, sizeof(buf));
    res.first = buf.s;
    file.read(buf.c, sizeof(buf));
    res.second = buf.s;
    return res;
}

vector<vector<Pixel>> get_data(ifstream &file, Header &h){
    uint32_t width, height;
    tie(width, height) = get_size(file);
    vector<vector<Pixel>> ret(height, vector<Pixel>(width));
    file.seekg(h.offset, ios::beg);

    raw<int_Pixel> px;
    int offset = (4 - (width * sizeof(int_Pixel)) % 4) % 4;
    for(int r = height-1;r >= 0; r--){
        for(int c = 0;c < (int) width; c++){
            file.read(px.c, sizeof(px));
            ret[r][c] = {px.s.R, px.s.G, px.s.B};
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

    raw<uint16_t> buf;
    file.seekg(0x1c, ios::beg);
    file.read(buf.c, sizeof(buf));
    if(buf.s != 8*sizeof(int_Pixel)){
        cerr << "Unsupported bits per pixel, please use " << std::dec << 8*sizeof(int_Pixel) << endl;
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
