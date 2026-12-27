#ifdef TABULATE_SINGLE_HEADER
#include <tabulate/tabulate.hpp>
#else
#include <tabulate/table.hpp>
#include <tabulate/markdown_exporter.hpp>
#endif

#include "test_utils.hpp"

int main() {
  tabulate_test::Harness t;
  using tabulate::FontAlign;
  using tabulate::MarkdownExporter;
  using Row_t = tabulate::Table::Row_t;

  {
    tabulate::Table table;
    table.add_row(Row_t{"Name", "Age"});
    table.add_row(Row_t{"Alice", "30"});
    table.column(1).format().font_align(FontAlign::right);
    MarkdownExporter exporter;
    t.expect_eq("markdown export produces a pipe table with an alignment row",
                exporter.dump(table), "| Name  |   Age |\n| :---- | ----: |\n| Alice |    30 |\n");
  }

  {
    // dump() must not permanently mutate the table's own formatting.
    tabulate::Table table;
    table.add_row(Row_t{"Name", "Age"});
    table.add_row(Row_t{"Alice", "30"});
    table.column(1).format().font_align(FontAlign::right);
    MarkdownExporter exporter;
    (void)exporter.dump(table);
    t.expect("table formatting is restored after markdown export", table,
             "+-------+-----+\n| Name  | Age |\n+-------+-----+\n| Alice |  30 |\n+-------+-----+");
  }

  {
    // dump() can be called more than once without corrupting state.
    tabulate::Table table;
    table.add_row(Row_t{"a"});
    MarkdownExporter exporter;
    std::string first = exporter.dump(table);
    std::string second = exporter.dump(table);
    t.expect_eq("markdown export is idempotent across repeated dump() calls", second, first);
  }

  {
    tabulate::Table table;
    table.add_row(Row_t{"only"});
    MarkdownExporter exporter;
    t.expect_eq("markdown export handles a single column", exporter.dump(table),
                "| only  |\n| :---- |\n");
  }

  {
    tabulate::Table table;
    table.add_row(Row_t{"mid"});
    table.column(0).format().font_align(FontAlign::center);
    MarkdownExporter exporter;
    t.expect_eq("markdown export uses :---: for center-aligned columns", exporter.dump(table),
                "|  mid  |\n| :---: |\n");
  }

  {
    // A '|' in cell text would end the cell early in a pipe table.
    tabulate::Table table;
    table.add_row(Row_t{"Expr", "Result"});
    table.add_row(Row_t{"a|b", "1"});
    MarkdownExporter exporter;
    t.expect_eq("markdown export escapes '|' in cell text", exporter.dump(table),
                "| Expr  | Result |\n| :---- | :----  |\n| a\\|b  | 1      |\n");
    t.expect("cell text is restored after markdown export", table,
             "+------+--------+\n| Expr | Result |\n+------+--------+\n| a|b  | 1      |\n+------+--------+");
  }

  // Each line ending must produce exactly one break, including CRLF.
  for (const char *line_break : {"\n", "\r\n", "\r"}) {
    tabulate::Table table;
    table.add_row(Row_t{"Name", "Notes"});
    const auto text = std::string("first") + line_break + "second";
    table.add_row(Row_t{"cpu", text});
    MarkdownExporter exporter;
    t.expect_eq("markdown export writes a line break as <br>", exporter.dump(table),
                "| Name  | Notes           |\n| :---- | :----           |\n"
                "| cpu   | first<br>second |\n");
    t.expect_eq("markdown export restores the original line ending", table[1][1].get_text(), text);
  }

  {
    // A configured width must not wrap a cell over several table rows.
    tabulate::Table table;
    table.add_row(Row_t{"Name", "Notes"});
    table.add_row(Row_t{"cpu", "first second"});
    table.column(1).format().width(8);
    MarkdownExporter exporter;
    t.expect_eq("markdown export does not wrap cells", exporter.dump(table),
                "| Name  | Notes        |\n| :---- | :----        |\n| cpu   | first second |\n");
    t.expect("column width is restored after markdown export", table,
             "+------+--------+\n| Name | Notes  |\n+------+--------+\n| cpu  | first  |\n"
             "|      | second |\n+------+--------+");
  }

  {
    // Vertical padding and height would add empty table rows.
    tabulate::Table table;
    table.add_row(Row_t{"Name", "Age"});
    table.add_row(Row_t{"Alice", "30"});
    table.format().padding_top(1).padding_bottom(1).height(4);
    MarkdownExporter exporter;
    t.expect_eq("markdown export adds no empty rows", exporter.dump(table),
                "| Name  | Age   |\n| :---- | :---- |\n| Alice | 30    |\n");
  }

  {
    // Reusing one exporter on a second table must restore that table's own text.
    tabulate::Table first;
    first.add_row(Row_t{"x|y"});
    tabulate::Table second;
    second.add_row(Row_t{"p|q"});
    MarkdownExporter exporter;
    (void)exporter.dump(first);
    (void)exporter.dump(second);
    t.expect("reused exporter restores the second table's text", second,
             "+-----+\n| p|q |\n+-----+");
  }

  return t.report();
}
