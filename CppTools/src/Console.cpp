#include "Console.h"
#include <algorithm>
#include <system_error>
#include <sys/wait.h>

// Exit code of a process from a pclose() status: 0-255 when it exited
// normally, -1 when pclose() failed or the process was killed by a signal.
static int decodeExitStatus(int pcloseStatus)
{
    if (pcloseStatus == -1 || !WIFEXITED(pcloseStatus))
    {
        return -1;
    }
    return WEXITSTATUS(pcloseStatus);
}

Console::Console()
{
    this->commandInProgress = false;
    this->stdOut.clear();
    this->status = -1;
}

Console::~Console()
{
    // The detached worker thread writes into this object: wait for it.
    std::unique_lock<std::mutex> lock(this->mtx);
    this->cv.wait(lock, [this]() { return !this->commandInProgress; });
}

void Console::printTable(std::vector<std::string> labels, std::vector<std::vector<std::string>> tableMatrix)
{
    // Rows may be shorter than the labels: missing cells are printed empty.
    auto cell = [&tableMatrix](size_t row, size_t col) -> std::string {
        return col < tableMatrix[row].size() ? tableMatrix[row][col] : std::string();
    };

    // Determine the maximum width of each column
    std::vector<size_t> column_widths(labels.size(), 0);
    for (size_t i = 0; i < labels.size(); i++) {
        column_widths[i] = labels[i].length();
        for (size_t j = 0; j < tableMatrix.size(); j++) {
            column_widths[i] = std::max(column_widths[i], cell(j, i).length());
        }
    }

    // Print the column labels
    for (size_t i = 0; i < labels.size(); i++) 
    {
        std::cout << std::setw(column_widths[i]) << std::left << labels[i] << " ";
    }
    std::cout << std::endl;

    // Print the separator line
    for (size_t i = 0; i < labels.size(); i++) 
    {
        std::cout << std::setw(column_widths[i]) << std::setfill('-') << "" << " ";
    }
    std::cout << std::setfill(' ') << std::endl;

    // Print the table data
    for (size_t i = 0; i < tableMatrix.size(); i++) 
    {
        for (size_t j = 0; j < labels.size(); j++) {
            std::cout << std::setw(column_widths[j]) << std::left << cell(i, j) << " ";
        }
        std::cout << std::endl;
    }
}

int Console::executeCommandBlock(const char *command, std::string &stdOut)
{
    std::string cmdOutput;
    char buffer[128];

    // Open a pipe to the command and read its output
    FILE* pipe = popen(command, "r");
    if (!pipe) 
    {
        stdOut = "Error executing the command.";
        return -1;
    }

    // Read the command output into the buffer
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) 
    {
        cmdOutput += buffer;
    }

    // Close the pipe
    int status = pclose(pipe);

    // Set the output string
    stdOut = cmdOutput;

    // Return the command exit code (same convention as executeCommandAsync)
    return decodeExitStatus(status);
}

bool Console::executeCommandAsync(const char *command)
{
        std::unique_lock<std::mutex> lock(this->mtx);
        if (this->commandInProgress) 
        {
            return false; // Command already running
        }

        this->commandInProgress = true;
        //this->stdOut.clear();
        // this->status = -1;

        // Launch a new thread to execute the command
        // Copy the command: the caller's buffer may be gone when the thread runs
        std::string cmd(command);
        std::thread t;
        try
        {
        t = std::thread([this, cmd]() 
        {
            try 
            {
                // Open a pipe to the command and read its output
                std::string cmdOutput;
                char buffer[8192];
                FILE* pipe = popen(cmd.c_str(), "r");
                if (!pipe) 
                {
                    throw std::runtime_error("Error executing the command.");
                }

                while (fgets(buffer, sizeof(buffer), pipe) != NULL) 
                {
                    cmdOutput += buffer;
                }

                int exitCode = pclose(pipe);

                std::lock_guard<std::mutex> lock(this->mtx);
                this->stdOut = cmdOutput;
                this->status = decodeExitStatus(exitCode);
                this->commandInProgress = false;
                cv.notify_all(); // Notify that the command has finished
            } catch (const std::exception& ex) 
            {
                std::lock_guard<std::mutex> lock(this->mtx);
                this->stdOut = "Error: ";
                this->stdOut += ex.what();
                this->status = -1;
                this->commandInProgress = false;
                cv.notify_all(); // Notify that the command has finished
            }
        });
        }
        catch (const std::system_error&)
        {
            // The thread could not be created: nothing is running.
            this->commandInProgress = false;
            return false;
        }

        t.detach();
        return true;
}


bool Console::hasCommandFinished()
{
    std::lock_guard<std::mutex> lock(this->mtx);
    return !this->commandInProgress;
}

int Console::commandResponse(std::string &stdOutResp)
{
    std::lock_guard<std::mutex> lock(this->mtx);
    stdOutResp = this->stdOut;
    return this->status;
}
