#include "main.h"

/*
* Do not change if its running
*/

#include <QFormLayout>
#include <QHBoxLayout>
#include <QTime>
#include <QPixmap>
#include <QFileDialog>

SheetConfig::SheetConfig(QWidget* parent) : QWidget(parent), autoUpdate(false) {

    setWindowTitle("SheetConfig");
    setGeometry(100, 100, 600, 400);

    // Menu bar
    menuBar = new QMenuBar(this);


    // File menu
    QMenu* fileMenu = menuBar->addMenu("File");
    QAction* saveAction = fileMenu->addAction("Save preset as .ini");
    QAction* loadAction = fileMenu->addAction("Load preset from .ini");
    fileMenu->addSeparator();
    QAction* clearAction = fileMenu->addAction("Clear all fields (!)");

    // Features menu
    QMenu* specialMenu = menuBar->addMenu("Features");
    QAction* toggleReadOnly = specialMenu->addAction("Lock Textboxes");
    toggleReadOnly->setCheckable(true);

    // Help menu
    QMenu* helpMenu = menuBar->addMenu("Help");
    QAction* aboutAction = helpMenu->addAction("Über SheetConfig");


    // All menu bar actions - korrekte Overloads mit Receiver + Slot verwenden

    // File
    connect(saveAction, &QAction::triggered, this, &SheetConfig::save_preset);
    connect(loadAction, &QAction::triggered, this, &SheetConfig::load_preset);

    // Features
    connect(toggleReadOnly, &QAction::toggled, this, &SheetConfig::lock_textboxes);
    connect(aboutAction, &QAction::triggered, this, &SheetConfig::show_about);

    // Set the layout
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Füge Menübar zu Layout hinzu
    layout->setMenuBar(menuBar);

    // Tab widget
    tabWidget = new QTabWidget(this);

    // Erster Tab: Inputs (mit FormLayout für Label+Eingabe)
    QWidget* tab_inputs = new QWidget(this);
    QFormLayout* form = new QFormLayout(tab_inputs);

    // 1. Name of Match
    inp_matchName = new QLineEdit(tab_inputs);
    inp_matchName->setPlaceholderText("Matchname zB. HSMW Wingman Cup");
    form->addRow("Matchname:", inp_matchName);

    // 2. Uhrzeit -> QTimeEdit mit Limits
    inp_time = new QTimeEdit(tab_inputs);
    inp_time->setDisplayFormat("HH:mm");            // 24-Stunden-Format
    inp_time->setTime(QTime::currentTime());        // Startwert (optional)
    inp_time->setMinimumTime(QTime(0, 0));          // Minimum 08:00
    inp_time->setMaximumTime(QTime(23, 59));        // Maximum 23:59
    inp_time->setKeyboardTracking(false);           // signal erst bei fertig editieren (optional)
    connect(inp_time, &QTimeEdit::timeChanged, this, &SheetConfig::on_change);
    form->addRow("Uhrzeit:", inp_time);


    // 3. Teams | two inputs in one row with separator
    QWidget* teamsWidget = new QWidget(tab_inputs);
    QHBoxLayout* teamsLayout = new QHBoxLayout(teamsWidget);
    teamsLayout->setContentsMargins(0, 0, 0, 0);
    inp_home = new QLineEdit(teamsWidget);
    inp_home->setPlaceholderText("Team 1");
    inp_away = new QLineEdit(teamsWidget);
    inp_away->setPlaceholderText("Team 2");
    QLabel* sep_t = new QLabel("-", teamsWidget);
    sep_t->setAlignment(Qt::AlignCenter);
    teamsLayout->addWidget(inp_home);
    teamsLayout->addWidget(sep_t);
    teamsLayout->addWidget(inp_away);
    form->addRow("Teams:", teamsWidget);

    // 3.1 Team Bilder -> Preview der Bilder und unten EntryLine mit Path
	// erzeuge 2 previews + 2 LineEdits für die pfade bitte
    // Team-Logos: zwei Previews + je ein LineEdit (Pfad) + Browse-Button
    QWidget* logosWidget = new QWidget(tab_inputs);
    QHBoxLayout* logosLayout = new QHBoxLayout(logosWidget);
    logosLayout->setContentsMargins(0, 0, 0, 0);
    logosLayout->setSpacing(10);

    auto makeLogoColumn = [this](QWidget* parent, const QString& placeholderText) -> QWidget* {
        QWidget* col = new QWidget(parent);
        QVBoxLayout* colL = new QVBoxLayout(col);
        colL->setContentsMargins(0, 0, 0, 0);
        colL->setSpacing(6);

        QLabel* preview = new QLabel(col);
        preview->setFixedSize(120, 120);                        // gewünschte Vorschaubildgröße
        preview->setFrameShape(QFrame::Box);
        preview->setAlignment(Qt::AlignCenter);
        preview->setText(placeholderText);
        preview->setStyleSheet("QLabel { background: #f0f0f0; }");

        QLineEdit* pathEdit = new QLineEdit(col);
        pathEdit->setPlaceholderText("Pfad zum Logo");

        QPushButton* browseBtn = new QPushButton("Browse...", col);

        colL->addWidget(preview, 0, Qt::AlignHCenter);
        colL->addWidget(pathEdit);
        colL->addWidget(browseBtn);

        // Verbindung: Browse öffnet Dateidialog und lädt das Bild in die Vorschau
        connect(browseBtn, &QPushButton::clicked, [this, preview, pathEdit]() {
            const QString file = QFileDialog::getOpenFileName(this, "Wähle Team-Logo", QString(), "Bilder (*.png *.jpg *.jpeg *.bmp);;Alle Dateien (*)");
            if (file.isEmpty())
                return;
            QPixmap pm(file);
            if (!pm.isNull()) {
                preview->setPixmap(pm.scaled(preview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                preview->setText(QString()); // entferne Placeholder-Text
                pathEdit->setText(file);
            }
            else {
                // falls Bild nicht geladen werden konnte, nur Pfad setzen
                pathEdit->setText(file);
            }
            });

        // optional: wenn Pfad manuell eingegeben wird, Bild laden beim Verlassen
        connect(pathEdit, &QLineEdit::editingFinished, [preview, pathEdit]() {
            const QString file = pathEdit->text();
            if (file.isEmpty())
                return;
            QPixmap pm(file);
            if (!pm.isNull())
                preview->setPixmap(pm.scaled(preview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            });

        return col;
        };

    QWidget* homeCol = makeLogoColumn(logosWidget, "Team 1");
    QWidget* awayCol = makeLogoColumn(logosWidget, "Team 2");

    logosLayout->addWidget(homeCol);
    logosLayout->addWidget(awayCol);

    // Füge die Logos als eine Zeile im Formular hinzu
    form->addRow("Team-Logos:", logosWidget);



    // 4. Name der Caster - Gametag | 2 Caster
    QWidget* casterWidget = new QWidget(tab_inputs);
    QHBoxLayout* casterLayout = new QHBoxLayout(casterWidget);
    teamsLayout->setContentsMargins(0, 0, 0, 0);
    inp_caster1_gt = new QLineEdit(casterWidget);
    inp_caster1_gt->setPlaceholderText("Caster 1 Username");
    inp_caster2_gt = new QLineEdit(casterWidget);
    inp_caster2_gt->setPlaceholderText("Caster 2 Username");

	inp_caster1_nm = new QLineEdit(casterWidget);
	inp_caster1_nm->setPlaceholderText("Caster 1 Klarname");
	inp_caster2_nm = new QLineEdit(casterWidget);
	inp_caster2_nm->setPlaceholderText("Caster 2 Klarname");
    QLabel* sep_c1 = new QLabel("-", casterWidget);
    QLabel* sep_c2 = new QLabel("-", casterWidget);
    sep_c1->setAlignment(Qt::AlignCenter);
    sep_c2->setAlignment(Qt::AlignCenter);
    casterLayout->addWidget(inp_caster1_gt);
    casterLayout->addWidget(sep_c1);
    casterLayout->addWidget(inp_caster2_gt);
	casterLayout->addWidget(inp_caster1_nm);
	casterLayout->addWidget(sep_c2);
	casterLayout->addWidget(inp_caster2_nm);

    form->addRow("Caster:", casterWidget);

	// 5. Eventuelle Gäste im Call | 2 Guests
    QWidget* guestsWidget = new QWidget(tab_inputs);
    QHBoxLayout* guestsLayout = new QHBoxLayout(guestsWidget);
    guestsLayout->setContentsMargins(0, 0, 0, 0);
    inp_gast1 = new QLineEdit(guestsWidget);
    inp_gast1->setPlaceholderText("Gast links");
    inp_gast2 = new QLineEdit(guestsWidget);
    inp_gast2->setPlaceholderText("Gast rechts");
    QLabel* sep_g = new QLabel("-", guestsWidget);
    sep_g->setAlignment(Qt::AlignCenter);
    guestsLayout->addWidget(inp_gast1);
    guestsLayout->addWidget(sep_g);
    guestsLayout->addWidget(inp_gast2);
    form->addRow("Gäste:", guestsWidget);

    // Endtext -> textbox
    inp_endtext = new QTextEdit(tab_inputs);
    inp_endtext->setPlaceholderText("Nächstes Match\nDatum + Uhrzeit");
    form->addRow("Endtext:", inp_endtext);




    tabWidget->addTab(tab_inputs, "Inputs");

    // Zweiter Tab: Settings
    QTextEdit* tab_settings = new QTextEdit(this);
    tabWidget->addTab(tab_settings, "Settings");

    layout->addWidget(tabWidget);

    // Unten
    check_AutoUpdate = new QCheckBox("Auto Update", this);
    connect(check_AutoUpdate, &QCheckBox::toggled, this, &SheetConfig::autoupdate_clicked);
    layout->addWidget(check_AutoUpdate);

    manual_update = new QPushButton("Update Information", this);
    connect(manual_update, &QPushButton::clicked, this, &SheetConfig::update_manual);
    layout->addWidget(manual_update);
}


// Hilfsfunktion: aktuelles QTextEdit aus dem TabWidget holen
QTextEdit* SheetConfig::currentTextEdit() const
{
    QWidget* w = tabWidget->currentWidget();
    return qobject_cast<QTextEdit*>(w);
}

void SheetConfig::swap_teams() {
    // Vertausche Teamnamen und Logos
	QString tempName = inp_home->text();
    inp_home->setText(inp_away->text());
	inp_away->setText(tempName);


}



void SheetConfig::autoupdate_clicked(bool checked) {
    // Wird ausgeführt wenn Checkbox (de)-aktiviert wird
    // Frage nach was der Fall ist -> (de)-aktiviere Update Feld -> Starte AutoUpdate und aktualisiere Variable
    autoUpdate = checked;
    if (autoUpdate) {
        // Vorbereitung für AutoUpdate

        // Setze Update Button auf disabled
        manual_update->setEnabled(false);


    }
    else {
        // AutoUpdate stoppen

        // Setze Update Button auf enabled
        manual_update->setEnabled(true);
    }

}

void SheetConfig::on_change() {
    // This is triggered if the text in a box is changed to update the txt files for autoupdating
}

void SheetConfig::update_manual() {
    // Manuelles Update -> Texte aus Entry Feldern holen und in die .txt Dateien schreiben
    // Beispiel: Werte lesen
    const QString matchName = inp_matchName ? inp_matchName->text() : QString();
    const QString time = inp_time ? inp_time->text() : QString();
    const QString home = inp_home ? inp_home->text() : QString();
    const QString away = inp_away ? inp_away->text() : QString();

    // TODO: hier actual speichern / verarbeiten
    Q_UNUSED(matchName);
    Q_UNUSED(time);
    Q_UNUSED(home);
    Q_UNUSED(away);
}

QImage SheetConfig::open_image() {
    QString fileName = QFileDialog::getSaveFileName(this, "Öffne Team Logo", {}, "Image files (*.png);;All files (*)");
    if (fileName.isEmpty())
        // Fehler -> Kein file angegeben
        return QImage();
    return QImage(fileName);
    
}

void SheetConfig::save_preset() {
    if (QTextEdit* te = currentTextEdit()) {
        QString fileName = QFileDialog::getSaveFileName(this, "Save Preset as .ini", {}, "Config files (*.ini);;All files (*)");
        if (fileName.isEmpty())
            return;
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.write(te->toPlainText().toUtf8());
            file.close();
        }
    }
}

void SheetConfig::load_preset() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Preset from .ini", {}, "Config files (*.ini);;All files (*)");
    if (fileName.isEmpty())
        return;
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString content = QString::fromUtf8(file.readAll());
        if (QTextEdit* te = currentTextEdit())
            te->setPlainText(content);
        file.close();
    }
}

void SheetConfig::lock_textboxes(bool checked) {
    // Sperre alle QLineEdit Felder im Inputs-Tab
    if (inp_matchName) inp_matchName->setReadOnly(checked);
    if (inp_time) inp_time->setReadOnly(checked);
    if (inp_home) inp_home->setReadOnly(checked);
    if (inp_away) inp_away->setReadOnly(checked);
}



void SheetConfig::show_about() {
    QMessageBox aboutBox(this);
    aboutBox.setWindowTitle("Über SheetConfig");

    // HTML-Inhalt mit anklickbaren Links
    aboutBox.setTextFormat(Qt::RichText); // Aktiviert HTML-Rendering
    aboutBox.setText(
        "<p>Moin!</p>"
        "<p>Diese App SheetConfig habe ich (Markus) für das OBS Stream-Layout gemacht</p>"
        "<p>Mein GitHub: <a href='https://github.com/inviHD'>https://github.com/inviHD</a></p>"
        "<p>Credits:</p>"
        "<ul>"
        "<li>Icon: <a href='https://icon-icons.com/icon/interface-clipboard-file-paper-document-office/132996'>Interface clipboard file paper Icon</a> by Royyan Wijaya, licensed under CC BY 4.0.</li>"
        "<li>Qt Framework: Licensed under LGPL.</li>"
        "</ul>"
        "<p>For more information visit:</p>"
        "<ul>"
        "<li><a href='https://creativecommons.org/licenses/by/4.0/'>CC BY 4.0</a></li>"
        "<li><a href='https://www.qt.io/licensing/open-source-lgpl-obligations'>Qt LGPL Obligations</a></li>"
        "<li><a href='https://www.gnu.org/licenses/lgpl-3.0.html'>LGPL v3.0</a></li>"
        "</ul>"
        "<p>Thanks for using this Program :D<br>~ Invi</p>"
    );

    aboutBox.setStandardButtons(QMessageBox::Ok);
    aboutBox.exec();
}