// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QElapsedTimer>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>

#include "mazecreatormenudialog.h"
#include "qtmazecreatormaindialog.h"
#include "qtmazecreatormenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_create_maze()
{
  const std::vector<std::vector<int>> maze = ribi::QtMazeCreatorMainDialog::CreateMaze(11);
  check(maze.size() == 11, "The maze has the size");
  check(maze[0][0] == 1, "The border is a wall");
  check(maze[5][5] == 0, "The center is a road");
  for (const auto& row: maze)
  {
    for (const int square: row)
    {
      check(square == 0 || square == 1, "Every square is a road or a wall");
    }
  }
}

void test_menu_dialog()
{
  ribi::MazeCreatorMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"MazeCreator", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"MazeCreator"} ) == 0, "Without arguments, show the help");
  check(d.Execute( {"MazeCreator", "-x"} ) == 1, "Unknown argument");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(200);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtMazeCreatorMainDialog d;
  d.show();
  // A smaller maze than the smallest is not possible
  press_key(d, Qt::Key_Minus);
  press_key(d, Qt::Key_Plus);
  press_key(d, Qt::Key_Minus);
  press_key(d, Qt::Key_A);
  // Let the maze rotate
  QElapsedTimer t;
  t.start();
  while (t.elapsed() < 200) { QApplication::processEvents(); }
  check(d.isVisible(), "The dialog is shown");
}

void test_qt_menu_dialog()
{
  ribi::QtMazeCreatorMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  check(d.isVisible(), "The menu is visible");
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_create_maze();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
