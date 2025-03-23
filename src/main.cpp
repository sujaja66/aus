#include "../include/DataManager.h"
#include "../include/Utility.h"
#include "../include/Filter.h"
#include "../include/RouterRecord.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
// #include <QApplication>
// #include <QFileDialog>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

using namespace std;

// std::string open_file_dialog(QApplication &app)
// {
//     QString file_path = QFileDialog::getOpenFileName(
//         nullptr,
//         "Open File",
//         QString(),
//         "All Files (*.*)");
//     return file_path.toStdString();
// }

int main(int argc, char *argv[])
{
    // if (isatty(STDOUT_FILENO) == 0)
    // {

    //     pid_t pid = fork();
    //     if (pid == 0)
    //     {
    //         execlp("gnome-terminal", "gnome-terminal", "--", argv[0], NULL);
    //         execlp("konsole", "konsole", "-e", argv[0], NULL);
    //         execlp("xterm", "xterm", "-e", argv[0], NULL);

    //         std::cerr << "Failed to open a terminal." << std::endl;
    //         exit(1);
    //     }
    //     else if (pid > 0)
    //     {
    //         return 0;
    //     }
    //     else
    //     {
    //         std::cerr << "Fork failed." << std::endl;
    //         return 1;
    //     }
    // }

    // QApplication app(argc, argv);

    // cout << "Opening file dialog..." << endl;
    // string filePath = open_file_dialog(app);
    // cout << "File path: " << filePath << endl;

    // if (filePath.empty())
    // {
    //     cerr << "No file selected. Exiting..." << endl;
    //     return 1;
    // }

    string filePath = "../data/RT.txt";

    DataManager dataManager = DataManager();
    dataManager.run(filePath);

    // return app.exec();
    return 0;
}
