#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef __APPLE__
const std::string COPY_CMD = "pbcopy";
const std::string PASTE_CMD = "pbpaste";
#else
const std::string COPY_CMD = "xclip -selection clipboard";
const std::string PASTE_CMD = "xclip -selection clipboard -o";
#endif

std::string history_path() {
  const char *home = getenv("HOME");
  return std::string(home) + "/.local/share/cbctl/history";
}

std::string read_stdin() {
  std::ostringstream ss;
  ss << std::cin.rdbuf();
  return ss.str();
}

void write_pipe(const std::string &cmd, const std::string &data) {
  FILE *pipe = popen(cmd.c_str(), "w");
  if (!pipe) {
    std::cerr << "Failed to open pipe\n";
    exit(1);
  }
  fwrite(data.c_str(), 1, data.size(), pipe);
  pclose(pipe);
}

std::string read_pipe(const std::string &cmd) {
  FILE *pipe = popen(cmd.c_str(), "r");
  if (!pipe)
    return "";

  char buffer[256];
  std::string result;

  while (fgets(buffer, sizeof(buffer), pipe))
    result += buffer;

  pclose(pipe);
  return result;
}

void append_history(const std::string &text) {
  std::filesystem::create_directories(
      std::filesystem::path(history_path()).parent_path());

  std::ofstream f(history_path(), std::ios::app);
  f << text << "\n";
}

std::vector<std::string> load_history() {
  std::vector<std::string> items;
  std::ifstream f(history_path());
  std::string line;

  while (std::getline(f, line))
    items.push_back(line);

  return items;
}

std::string join_args(int start, int argc, char *argv[]) {
  std::ostringstream ss;
  for (int i = start; i < argc; i++) {
    if (i > start)
      ss << " ";
    ss << argv[i];
  }
  return ss.str();
}

std::string read_file(const std::string &path) {
  std::ifstream f(path, std::ios::binary);
  std::ostringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

std::string base64_encode(const std::string &in) {
  static const char table[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

  std::string out;
  int val = 0, valb = -6;

  for (unsigned char c : in) {
    val = (val << 8) + c;
    valb += 8;
    while (valb >= 0) {
      out.push_back(table[(val >> valb) & 0x3F]);
      valb -= 6;
    }
  }

  if (valb > -6)
    out.push_back(table[((val << 8) >> (valb + 8)) & 0x3F]);
  while (out.size() % 4)
    out.push_back('=');

  return out;
}

int main(int argc, char *argv[]) {

  bool paste = false;
  bool clear = false;
  bool show_history = false;
  bool select = false;
  bool watch = false;
  std::string file;
  std::string base64_file;

  int i = 1;

  while (i < argc) {
    std::string a = argv[i];

    if (a == "--paste" || a == "-p")
      paste = true;
    else if (a == "--clear" || a == "-c")
      clear = true;
    else if (a == "--history" || a == "-H")
      show_history = true;
    else if (a == "--select" || a == "-s")
      select = true;
    else if (a == "--watch" || a == "-w")
      watch = true;
    else if ((a == "--file" || a == "-f") && i + 1 < argc)
      file = argv[++i];
    else if ((a == "--base64" || a == "-b") && i + 1 < argc)
      base64_file = argv[++i];
    else
      break;

    i++;
  }

  if (paste) {
    std::cout << read_pipe(PASTE_CMD);
    return 0;
  }

  if (clear) {
    write_pipe(COPY_CMD, "");
    return 0;
  }

  if (show_history) {
    auto items = load_history();
    for (size_t i = 0; i < items.size(); i++)
      std::cout << i << " " << items[i] << "\n";
    return 0;
  }

  if (select) {
    auto items = load_history();

    for (size_t i = 0; i < items.size(); i++)
      std::cout << i << " " << items[i] << "\n";

    std::cout << "Select: ";
    size_t n;
    std::cin >> n;

    if (n < items.size())
      write_pipe(COPY_CMD, items[n]);

    return 0;
  }

  if (watch) {
    std::string last;

    while (true) {
      std::string now = read_pipe(PASTE_CMD);

      if (now != last) {
        std::cout << now << "\n";
        append_history(now);
        last = now;
      }

      std::this_thread::sleep_for(std::chrono::seconds(1));
    }
  }

  std::string text;

  if (!file.empty())
    text = read_file(file);

  else if (!base64_file.empty())
    text = base64_encode(read_file(base64_file));

  else if (i < argc)
    text = join_args(i, argc, argv);

  else
    text = read_stdin();

  if (text.empty()) {
    std::cerr << "No input\n";
    return 1;
  }

  write_pipe(COPY_CMD, text);
  append_history(text);

  std::cout << "Copied to clipboard\n";
}
