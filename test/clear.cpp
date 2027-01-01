#ifdef TABULATE_SINGLE_HEADER
#include <tabulate/tabulate.hpp>
#else
#include <tabulate/table.hpp>
#endif

#include "test_utils.hpp"

// Regression coverage for https://github.com/p-ranav/tabulate/issues/48.
int main() {
  tabulate_test::Harness t;
  using Row_t = tabulate::Table::Row_t;

  tabulate::Table empty;
  t.expect_eq("clear returns the table", &empty.clear() == &empty ? "yes" : "no", "yes");
  empty.clear();
  t.expect_eq("empty table has no rows", std::to_string(empty.size()), "0");
  t.expect_eq("empty table has no columns", std::to_string(empty.dimensions().second), "0");
  t.expect("cleared empty table renders nothing", empty, "");

  tabulate::Table table;
  table.format().padding_left(0).padding_right(0);
  table.add_row(Row_t{"a", "b", "c"});
  table.add_row(Row_t{"d", "e", "f"});
  table[0][0].format().width(20);
  tabulate::Table copy = table;
  const auto copy_text = copy.str();

  table.clear();
  t.expect_eq("clear removes every row", std::to_string(table.size()), "0");
  t.expect_eq("clear resets column count", std::to_string(table.dimensions().second), "0");
  t.expect_eq("cleared table has no iterated rows", table.begin() != table.end() ? "yes" : "no",
              "no");
  t.expect("cleared table renders nothing", table, "");
  t.expect("clearing leaves an existing copy intact", copy, copy_text);
  t.expect_eq("copy retains its columns", std::to_string(copy.dimensions().second), "3");

  table.add_row(Row_t{"x"});
  t.expect_eq("new row starts at zero", table[0][0].get_text(), "x");
  t.expect_eq("new row establishes a new column count", std::to_string(table.dimensions().second),
              "1");
  t.expect("table format survives while cell format is removed", table, "+-+\n|x|\n+-+");
  t.expect("adding rows after clear leaves the copy intact", copy, copy_text);

  table.clear().clear();
  tabulate::Table nested;
  nested.add_row(Row_t{"nested"});
  table.add_row(Row_t{nested});
  t.expect_eq("nested rows can be added after repeated clearing", table[0][0].get_text(),
              nested.str());
  t.expect_eq("reused table has one row", std::to_string(table.size()), "1");

  return t.report();
}
