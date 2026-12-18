# fsys local helper lib.
## bool NewFile(string name, string content)
- Takes a file name and a string to put into the file.
- Wipes previous data before writing, use with care.
```cpp
    static inline bool NewFile(const std::string& name, const std::string& val){
        std::filesystem::create_directories(static_cast<std::filesystem::path>(name).parent_path());
        std::ofstream out(name, std::ios::out | std::ios::trunc);
        if (!out) {
            std::cerr << "Failed to open file\n";
            return false;
        }
        out << val;
        out.close();
        return true;
    }
```
## string ImportRawFile(string path)
- Takes a file name and returns file contents in string.
- removes \r before returning the content. doesnt modify the actual contents of the file, only returns a modified version.
```cpp
    static inline std::string ImportRawFile(const std::string& path){
        if(!std::filesystem::exists(path)){ return "/unk/"; }

        std::ifstream file(path, std::ios::binary);
        const auto size = std::filesystem::file_size(path);
        std::string bytes(size, '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(size));
        bytes.resize(static_cast<size_t>(file.gcount()));
        bytes.erase(std::remove(bytes.begin(), bytes.end(), '\r'), bytes.end()); //remove \r so editing software stops adding bitchy extra lines.
        return bytes;
    }
```
