// JTDX-ON: checks that the user guide (docs/GUIDE.<lang>.md) is read by Qt's
// Markdown reader the way the program shows it (Help > JTDX-ON user guide, F1):
// every table of the file must come out as a table, not as lines of "|".
//
//   guide_check <file.md> <number of tables expected>
#include <QGuiApplication>
#include <QTextDocument>
#include <QTextFrame>
#include <QTextTable>
#include <QFile>
#include <QString>
#include <cstdio>
#include <cstdlib>

int main (int argc, char * argv[])
{
  QGuiApplication app {argc, argv};
  if (argc < 3) { std::fprintf (stderr, "usage: guide_check <file.md> <tables>\n"); return 2; }
  QFile file {QString::fromLocal8Bit (argv[1])};
  if (!file.open (QIODevice::ReadOnly)) { std::fprintf (stderr, "cannot read %s\n", argv[1]); return 2; }
  QTextDocument doc;
  doc.setMarkdown (QString::fromUtf8 (file.readAll ()));
  int tables = 0;
  for (auto * frame : doc.rootFrame ()->childFrames ()) {
    if (auto * table = qobject_cast<QTextTable *> (frame)) {
      ++tables;
      std::printf ("table %2d: %2d rows x %d columns, first cell \"%s\"\n", tables, table->rows (), table->columns (),
                   table->cellAt (0, 0).firstCursorPosition ().block ().text ().toUtf8 ().constData ());
    }
  }
  int const stray = doc.toPlainText ().count ("| ---");
  std::printf ("%d blocks, %d tables, %d table lines left as text\n", doc.blockCount (), tables, stray);
  int const wanted = std::atoi (argv[2]);
  if (tables != wanted || stray) { std::fprintf (stderr, "expected %d tables and no table line left as text\n", wanted); return 1; }
  return 0;
}
