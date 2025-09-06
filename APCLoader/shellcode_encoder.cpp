#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Base64编码表
static const std::string base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// 辅助函数：判断字符是否为Base64字符
inline bool is_base64(unsigned char c) 
{
    return (isalnum(c) || (c == '+') || (c == '/'));
}

// 将二进制数据编码为Base64字符串
std::string Base64Encode(const std::vector<unsigned char>& bytes) 
{
    std::string ret;
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];
    const unsigned char* byte_data = bytes.data();
    size_t in_len = bytes.size();

    while (in_len--) 
    {
        char_array_3[i++] = *(byte_data++);
        if (i == 3) 
        {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; (i < 4); i++)
                ret += base64_chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) 
    {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = 64; // '=' 字符的索引

        for (j = 0; (j < i + 1); j++)
            ret += base64_chars[char_array_4[j]];

        while ((i++ < 3))
            ret += '=';
    }

    return ret;
}

// 从文件读取二进制数据
std::vector<unsigned char> ReadBinaryFile(const std::string& filename) 
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open())
    {
        throw std::runtime_error("无法打开文件: " + filename);
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<unsigned char> buffer(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
    {
        throw std::runtime_error("读取文件失败: " + filename);
    }

    return buffer;
}

// 将字符串写入文件
void WriteStringToFile(const std::string& data, const std::string& filename) 
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("无法创建输出文件: " + filename);
    }

    file << data;
    if (!file.good())
    {
        throw std::runtime_error("写入文件失败: " + filename);
    }
}

int main(int argc, char* argv[])
{
    if (argc != 3) 
    {
        std::cerr << "用法: " << argv[0] << " <输入shellcode文件> <输出base64文件>" << std::endl;
        std::cerr << "示例: " << argv[0] << " shellcode.bin encoded.txt" << std::endl;
        return 1;
    }

    try 
    {
        // 读取原始shellcode文件
        std::vector<unsigned char> shellcode = ReadBinaryFile(argv[1]);
        std::cout << "成功读取 " << shellcode.size() << " 字节的shellcode" << std::endl;

        // 进行Base64编码
        std::string encoded = Base64Encode(shellcode);
        std::cout << "Base64编码完成，编码后长度: " << encoded.size() << " 字符" << std::endl;

        // 保存编码结果到文件
        WriteStringToFile(encoded, argv[2]);
        std::cout << "编码结果已保存到: " << argv[2] << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
