#ifndef MAIN_H
#define MAIN_H

#include <QApplication>
#include <QClipboard>
#include <QFile>
#include <QFileDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QLineEdit>
#include <QMenuBar>
#include <QTabWidget>
#include <QCheckBox>
#include <QTimeEdit> // neu

class SheetConfig : public QWidget {
    Q_OBJECT

public:
    SheetConfig(QWidget* parent = nullptr);

private slots:
    void autoupdate_clicked(bool checked);
    void on_change();
    void update_manual();
	void swap_teams();
    QImage open_image();
    void save_preset();
    void load_preset();
    void lock_textboxes(bool checked);
    void show_about();

private:
    // Hilfsfunktion: aktuelles QTextEdit im TabWidget
    QTextEdit* currentTextEdit() const;

    QMenuBar* menuBar;
    QTabWidget* tabWidget;
    QCheckBox* check_AutoUpdate;
    QPushButton* manual_update;

    // Input-Felder (erste Registerkarte)
    QLineEdit* inp_matchName;
    QTimeEdit* inp_time;      // geändert: QTimeEdit statt QLineEdit
    QLineEdit* inp_home;
    QLineEdit* inp_away;

    QImage logo_team1;
	QImage logo_team2;

    // Caster
	QLineEdit* inp_caster1_gt;
	QLineEdit* inp_caster2_gt;
	QLineEdit* inp_caster1_nm;
	QLineEdit* inp_caster2_nm;

    // Gäste
    QLineEdit* inp_gast1;
    QLineEdit* inp_gast2;

    // Endtext
    QTextEdit* inp_endtext;


    bool autoUpdate;
};

#endif // MAIN_H