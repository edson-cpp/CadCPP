#ifndef USEFUL_HPP
#define USEFUL_HPP
#include <string>
#include <filesystem>
#include <print>
#include <fstream>

class Useful
{
private:
    /* data */
public:
    Useful(/* args */);
    ~Useful();
    void MainMenu();
    void MasterDataMenu();
    int IntField(std::string msg);
    float FloatField(std::string msg);
    std::string StringField(std::string msg = "", int width = 0, bool change = false, std::string value = "");

    /*
        ---> Exports data to text file
        :param cls: class that will export the data
        :param orig:  origin of the data to be exported (inform in uppercase)
        :return: Without return
    */
    template<typename T>
    void ExportTextFile(T& cls, const std::string& orig) {
        int id = IntField("Enter the " + orig + " ID [0 = All]: ");
        auto records = cls.ListRecords(id, false);

        if (!records.empty()) {
            std::string filename = StringField("Enter the file name: ", 50);
            if (!filename.ends_with(".txt")) filename += ".txt";

            std::string dir;

            while (true) {
                dir = StringField("Enter full directory path [C = cancel]: ", 200);

                if (dir == "C" || dir == "c") break;
                if (std::filesystem::exists(dir)) break;

                std::println("Directory does not exist!");
            }

            if (dir != "C" && dir != "c") {
                try
                {
                    for (auto& ch : dir)
                        if (ch == '\\') ch = '/';

                    if (!dir.ends_with('/'))
                        dir.push_back('/');

                    std::ofstream file(dir + filename);
                    if (!file.is_open()) {
                        std::println("Unable to open file.");
                        return;
                    }

                    for (const auto& item : records)
                        file << item.toString() << "\n";

                    std::println("{0}\nExport completed successfully.\n{0}", std::string(40, '-'));
                }
                catch(const std::exception& e)
                {
                    std::cerr << "An error occurred while exporting the data.\n" << e.what() << '\n';
                }
                
            }
        }
    }
};

#endif //USEFUL_HPP