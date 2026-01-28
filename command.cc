
/*
 *
 *
 * Template file.
 * You will need to add more code here to execute the command table.
 *
 * NOTE: You are responsible for fixing any bugs this code may have!
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <time.h>
#include <glob.h>
#include <wordexp.h>
#include <vector>
#include <string>
#include <cctype>
#include <iostream>
#include <sstream>
#include "command.h"
#include "tokenizer.h"
#include <linux/limits.h>
#include <ctime>
#include <fstream>

std::string delim_of_redirection;

void parse(std::vector<Token> &tokens)
{
    Command currentCommand;
    SimpleCommand *currentSimpleCommand = new SimpleCommand();
    bool errorOccurred = false;
    /*
    Implement this function
    you must parse for all possible tokens scenario
    right now command.execute only print the format , you will inject it in your logic.

    */

    size_t i = 0;

    if (tokens.empty())
    {
        std::cerr << "Error: no tokens provided" << std::endl;
        errorOccurred = true;
        return;
    }

    while (i < tokens.size() - 1)
    {
        const std::string &value = tokens[i].value;

        if (value == "|")
        {
            if (currentSimpleCommand->_numberOfArguments == 0)
            {
                std::cerr << "Error: Empty command before |\n";
                errorOccurred = true;
                break;
            }
            if (i + 1 >= tokens.size())
            {
                std::cerr << "Error: No command found after |\n";
                errorOccurred = true;
                break;
            }
            currentCommand.insertSimpleCommand(currentSimpleCommand);
            currentSimpleCommand = new SimpleCommand();
            Command::_currentSimpleCommand = currentSimpleCommand;
        }
        else if (value == ">>")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._outFile = strdup(tokens[++i].value.c_str());
                currentCommand._append = 1;
            }
            else
            {
                std::cerr << "Error: Missing output file after >>\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == ">")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._outFile = strdup(tokens[++i].value.c_str());
            }
            else
            {
                std::cerr << "Error: Missing input file after >\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == "<")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._inputFile = strdup(tokens[++i].value.c_str());
            }

            else
            {
                std::cerr << "Error: Missing input file after <\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == "2>")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._errFile = strdup(tokens[++i].value.c_str());
            }
            else
            {
                std::cerr << "Error: Missing output error file after 2>\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == "2>>")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._append = 1;
                currentCommand._errFile = strdup(tokens[++i].value.c_str());
            }
            else
            {
                std::cerr << "Error: Missing output error file after 2>>\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == ">>&")
        {
            if (i + 1 < tokens.size() - 1)
            {
                currentCommand._out_error = 1;
                currentCommand._outFile = strdup(tokens[i+1].value.c_str());
                currentCommand._errFile = strdup(tokens[++i].value.c_str());
            }
            else
            {
                std::cerr << "Error: Missing output file after &>\n";
                errorOccurred = true;
                break;
            }
        }
        else if (value == "&")
        {
            currentCommand._background = 1;
        }
        else
        {
            currentSimpleCommand->insertArgument(strdup(tokens[i].value.c_str()));
        }

        if (i + 1 == tokens.size() - 1 || tokens[i + 1].value == "")
        {
            currentCommand.insertSimpleCommand(currentSimpleCommand);
            currentSimpleCommand = new SimpleCommand();
            Command::_currentSimpleCommand = currentSimpleCommand;
        }
        i++;
    }

    if (!errorOccurred)
    {
        currentCommand.execute();
    }
    else
    {
        currentCommand.clear();
        currentCommand.prompt();
    }
}

SimpleCommand::SimpleCommand()
{
    _numberOfAvailableArguments = 5;
    _numberOfArguments = 0;
    _arguments = (char **)malloc(_numberOfAvailableArguments * sizeof(char *));
}

void SimpleCommand::insertArgument(char *argument)
{
    if (_numberOfAvailableArguments == _numberOfArguments + 1)
    {
        _numberOfAvailableArguments *= 2;
        _arguments = (char **)realloc(_arguments,
                                      _numberOfAvailableArguments * sizeof(char *));
    }

    _arguments[_numberOfArguments] = argument;
    _arguments[_numberOfArguments + 1] = NULL;

    _numberOfArguments++;
}

Command::Command()
{
    _numberOfAvailableSimpleCommands = 1;
    _simpleCommands = (SimpleCommand **)
        malloc(_numberOfSimpleCommands * sizeof(SimpleCommand *));

    _numberOfSimpleCommands = 0;
    _outFile = 0;
    _inputFile = 0;
    _errFile = 0;
    _background = 0;
}

void Command::insertSimpleCommand(SimpleCommand *simpleCommand)
{
    if (_numberOfAvailableSimpleCommands == _numberOfSimpleCommands)
    {
        _numberOfAvailableSimpleCommands *= 2;
        _simpleCommands = (SimpleCommand **)realloc(_simpleCommands,
                                                    _numberOfAvailableSimpleCommands * sizeof(SimpleCommand *));
    }

    _simpleCommands[_numberOfSimpleCommands] = simpleCommand;
    _numberOfSimpleCommands++;
}

void Command::clear()
{
    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        for (int j = 0; j < _simpleCommands[i]->_numberOfArguments; j++)
        {
            free(_simpleCommands[i]->_arguments[j]);
        }

        free(_simpleCommands[i]->_arguments);
        free(_simpleCommands[i]);
    }

    if (_outFile)
    {
        free(_outFile);
    }

    if (_inputFile)
    {
        free(_inputFile);
    }

    if (_errFile)
    {
        free(_errFile);
    }

    _numberOfSimpleCommands = 0;
    _outFile = 0;
    _inputFile = 0;
    _errFile = 0;
    _background = 0;
}

void Command::print()
{
    printf("\n\n");
    printf("              COMMAND TABLE                \n");
    printf("\n");
    printf("  #   Simple Commands\n");
    printf("  --- ----------------------------------------------------------\n");

    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        printf("  %-3d ", i);
        for (int j = 0; j < _simpleCommands[i]->_numberOfArguments; j++)
        {
            printf("\"%s\" \t", _simpleCommands[i]->_arguments[j]);
        }
    }

    printf("\n\n");
    printf("  Output       Input        Error        Err&Out       Background\n");
    printf("  ------------ ------------ ------------ ------------ ------------\n");
    printf("  %-12s %-12s %-12s %-12s %-12s\n", _outFile ? _outFile : "default",
           _inputFile ? _inputFile : "default", _errFile ? _errFile : "default", _out_error == 1 ? _errFile : "default", _background ? "YES" : "NO");
    printf("\n\n");
}

void handler(int pid, int status)
{
    std::time_t now = std::time(nullptr);
    char *timestamp = std::ctime(&now);
    timestamp[strcspn(timestamp, "\n")] = '\0';
    std::fstream log;
    log.open("log.txt", std::ios::app);
    log << timestamp << ": Child process with PID " << pid << " exited with code " << WEXITSTATUS(status) << "\n";
    log.close();
}

void Command::execute()
{
    if (_numberOfSimpleCommands == 1 && strcmp(_simpleCommands[0]->_arguments[0], "exit") == 0)
    {
        clear();
        printf("GoodBye\n");
        exit(0);
    }
    print();

    if (_numberOfSimpleCommands == 1 && strcmp(_simpleCommands[0]->_arguments[0], "cd") == 0)
    {
        char *target;

        if (_simpleCommands[0]->_numberOfArguments < 2)
        {
            target = getenv("HOME");
            if (!target)
                target = "/";
        }
        else
        {
            target = _simpleCommands[0]->_arguments[1];
        }
        printf("Changing to directory '%s'\n", target);
        if (chdir(target) == 0)
        {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL)
            {
                printf("You are now in %s\n", cwd);
            }
        }
        else
        {
            printf("cd failed");
        }

        clear();
        prompt();
        return;
    }

    int pid[_numberOfSimpleCommands];
    int pipe_fds[_numberOfSimpleCommands - 1][2];

    if (_numberOfSimpleCommands > 1)
    {
        for (int i = 0; i < _numberOfSimpleCommands - 1; i++)
        {
            pipe(pipe_fds[i]);
        }
    }
    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        pid[i] = fork();
        if (pid[i] < 0)
        {
            printf("Error: forking of parent process was unsuccessful");
            return;
        }
        if (pid[i] == 0)
        {
            if (_numberOfSimpleCommands > 1)
            {
                if (i > 0)
                {
                    if (dup2(pipe_fds[i - 1][0], STDIN_FILENO) < 0)
                    {
                        printf("dup2 failed for pipe input");
                        exit(1);
                    }
                }
                if (i < _numberOfSimpleCommands - 1)
                {
                    if (dup2(pipe_fds[i][1], STDOUT_FILENO) < 0)
                    {
                        printf("dup2 failed for pipe output");
                        exit(1);
                    }
                }
            }

            if (i == _numberOfSimpleCommands - 1 && _outFile != NULL && _outFile[0] != '\0')
            {
                int file;
                if (_append == 1)
                {
                    file = open(_outFile, O_WRONLY | O_APPEND | O_CREAT, 0644);
                }
                else
                {
                    file = open(_outFile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                }

                if (file < 1)
                {
                    printf("open failed");
                    exit(1);
                }

                if (dup2(file, STDOUT_FILENO) < 0)
                {
                    printf("dup2 failed");
                    close(file);
                    exit(1);
                }
                // close(file);
            }

            if (i == 0 && _inputFile != NULL && _inputFile[0] != '\0')
            {
                int file = open(_inputFile, O_RDONLY);

                if (file < 0)
                {
                    printf("open failed");
                    exit(1);
                }
                if (dup2(file, STDIN_FILENO) < 0)
                {
                    printf("dup2 failed");
                    exit(1);
                }
                // close(file);
            }
            for (int j = 0; j < _numberOfSimpleCommands - 1; j++)
            {
                close(pipe_fds[j][0]);
                close(pipe_fds[j][1]);
            }
            if (_out_error == 1)
            {
                int file;
                if (i == _numberOfSimpleCommands - 1 && _outFile != NULL && _outFile[0] != '\0')
                {
                    if (_append == 1)
                    {
                        file = open(_errFile, O_WRONLY | O_APPEND | O_CREAT, 0644);
                    }
                    else
                    {
                        file = open(_errFile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                    }
                    if (file < 1)
                    {
                        printf("open failed");
                        exit(1);
                    }
                    if (dup2(file, STDOUT_FILENO) < 0)
                    {
                        printf("dup2 failed");
                        close(file);
                        exit(1);
                    }
                    if (dup2(file, STDERR_FILENO) < 0)
                    {
                        printf("dup2 failed");
                        close(file);
                        exit(1);
                    }
                    // close(file);
                    // printf("Error: couldn't execute command: %s\n", strerror(errno));
                }
            }
            else if (i == _numberOfSimpleCommands - 1 && _errFile != NULL && _errFile[0] != '\0')
            {
                int file;
                if (_append == 1)
                {
                    file = open(_errFile, O_WRONLY | O_APPEND | O_CREAT, 0644);
                }
                else
                {
                    file = open(_errFile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                }
                if (file < 1)
                { 
                    printf("open failed");
                    exit(1);
                }
                if (dup2(file, STDOUT_FILENO) < 0)
                {
                    printf("dup2 failed");
                    close(file);
                    exit(1);
                }
                if (dup2(file, STDERR_FILENO) < 0)
                {
                    printf("dup2 failed");
                    close(file);
                    exit(1);
                }
                close(file);
                printf("Error: couldn't execute command: %s\n", strerror(errno));
            }
            if (execvp(*(_simpleCommands[i]->_arguments), _simpleCommands[i]->_arguments) == -1)
            {
                printf("Error: couldn't execute command: %s\n", strerror(errno));
                exit(1);
            }
        }
        if (pid[i] > 0)
        {
            if (_background != 1)
            {
                close(pipe_fds[i - 1][0]);
                close(pipe_fds[i - 1][1]);
                for (int i = 0; i < _numberOfSimpleCommands; i++)
                {
                    int status;
                    waitpid(pid[i], &status, 0);
                    handler(pid[i], status);
                }
            }
            else
            {
                int status;
                waitpid(pid[i], &status, WNOHANG);
                printf("[%d]\n", pid[_numberOfSimpleCommands - 1]);
                handler(pid[i], status);
            }
        }
    }

    clear();
    prompt();
}

void Command::prompt()
{
    printf("myshell>");
    fflush(stdout);
    std::string input;
    while (true)
    {
        std::getline(std::cin, input);               // read until newline
        std::vector<Token> tokens = tokenize(input); // create a vector of tokens named tokens
        parse(tokens);
    }
}

Command Command::_currentCommand;
SimpleCommand *Command::_currentSimpleCommand;

int main()
{
    signal(SIGINT, SIG_IGN);
    // signal(SIGCHLD, handler);
    Command::_currentCommand.prompt();
    return 0;
}
