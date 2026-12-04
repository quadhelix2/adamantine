// Entry.cpp
// GPL v2
// By quadhelix.
// This creates a baseline for the entry of our application, Adamantine.

// Includes
#include <cstdio>
#include <string>
#include <stdexcept>
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <sys/wait.h>

// Constants. Change these if using another system other than systemd.
const std::string Version = ("0.1");
const std::string cmd = ("journalctl -u sudo --no-pager 2>&1");
const std::string cmd_login = ("journalctl -u systemd-logind --no-pager 2>&1");
const std::string cmd_su = ("journalctl -u su --no-pager 2>&1");
const std::string clearatstart = ("tput smcup 2>/dev/null && tput clear 2>/dev/null");
const std::string clearatend   = ("tput rmcup 2>/dev/null");

int systemd();
int read_sudo();
int read_login();
int read_su();
int run_cmd(const std::string& c);

int main() {
	std::fflush(stdout);
	system(clearatstart.c_str());

	printf("Adamantine Server Tracking Application. Version %s\n", Version.c_str());
	printf("Type 'help' for a list of commands, or type systemd if not using a systemd system.\n");

	std::string input;
	while (true) {
		std::cout << "\n> ";
		if (!std::getline(std::cin, input)) break;

		for (auto& ch : input) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

		if (input == "help") {
			printf("Commands:\n  help     - show this list\n  systemd  - info about systemd support\n  read     - read the sudo journal\n  login    - read the systemd-logind journal\n  su       - read the su journal\n  exit     - quit\n");
		} else if (input == "systemd") {
			systemd();
		} else if (input == "read") {
			read_sudo();
		} else if (input == "login") {
			read_login();
		} else if (input == "su") {
			read_su();
		} else if (input == "exit" || input == "quit") {
			break;
		} else if (input.empty()) {
			continue;
		} else {
			printf("Unknown command: %s\n", input.c_str());
		}
	}

	system(clearatend.c_str());
	return 0;
}

int systemd() {
	printf ("This application currently only supports distros using Systemd. This is due to the lack of journalctl. If using an alternative, change the constant under 'cmd' and rebuild from source.");
	return 0;
}

int read_sudo() {
	return run_cmd(cmd);
}

int read_login() {
	return run_cmd(cmd_login);
}

int read_su() {
	return run_cmd(cmd_su);
}

int run_cmd(const std::string& c) {
	FILE* pipe = popen(c.c_str(), "r");
	if (!pipe) {
		perror("popen");
		return 1;
	}
	char buf[4096];
	bool any = false;
	while (fgets(buf, sizeof buf, pipe) != nullptr) {
		any = true;
		fputs(buf, stdout);
	}
	int rc = pclose(pipe);
	if (rc == -1) {
		perror("pclose");
		return 1;
	}
	if (WIFEXITED(rc)) {
		int status = WEXITSTATUS(rc);
		if (status == 127) {
			fprintf(stderr, "journalctl not found. Adamantine currently requires systemd.\n");
		} else if (status == 0 && !any) {
			printf("No entries found.\n");
		}
		return status;
	}
	return 1;
}
