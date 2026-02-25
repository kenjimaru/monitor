#pragma once
#include "event.hpp"
#include <vector>
#include <string>

class Storage {
public:
  explicit Storage(std::string path);

  void append(const event& e) const;
  std::vector<event> load_all() const;
  void remove_date(const std::string& date) const;

private:
  std::string path_;
};
