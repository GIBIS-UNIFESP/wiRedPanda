// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Ui/TestLanguageManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QLibraryInfo>
#include <QRegularExpression>
#include <QSet>
#include <QSignalSpy>
#include <QTranslator>
#include <QXmlStreamReader>

#include "App/Core/Settings.h"
#include "App/UI/LanguageManager.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

void TestLanguageManager::testAvailableLanguages()
{
    // availableLanguages() always includes the hardcoded "en" fallback even when the ":/i18n"
    // resource directory is empty (LanguageManager.cpp), so !isEmpty() alone can never catch a
    // regression that silently drops the ~39 real wpanda_*.qm translations from the embedded
    // resources. Those are embedded only via qt_add_translations(wiredpanda ...)
    // (CMakeLists.txt), scoped to the "wiredpanda" executable target specifically — not
    // available in this test binary — so skip rather than fail when only the fallback is
    // found, the same pattern the Qt-translations tests below already use.
    LanguageManager manager;
    QStringList languages = manager.availableLanguages();
    QVERIFY(languages.contains("en"));
    if (languages.size() == 1) {
        QSKIP("Only the hardcoded \"en\" fallback was found — wpanda_*.qm translations are "
              "embedded only in the \"wiredpanda\" executable target, not in this test binary");
    }
    QVERIFY(languages.contains("de"));
    QVERIFY(languages.contains("pt_BR"));
}

void TestLanguageManager::testSetLanguage()
{
    // loadTranslation() documents that it "Emits translationChanged() after the translators
    // are installed" (LanguageManager.h) — verify that actually happens.
    LanguageManager manager;
    QSignalSpy translationChangedSpy(&manager, &LanguageManager::translationChanged);

    manager.loadTranslation("en");

    // loadTranslation persists the choice and notifies listeners so the UI retranslates.
    QCOMPARE(Settings::language(), QStringLiteral("en"));
    QCOMPARE(translationChangedSpy.count(), 1);
}

void TestLanguageManager::testQtTranslationsPathExists()
{
    // QLibraryInfo::TranslationsPath resolves relative to the running executable
    // via qt.conf. In a deployed app (windeployqt / macdeployqt / AppImage) this
    // directory is populated with qt_*.qm files; in a plain build tree it is not.
    // Skip rather than fail so regular CI builds stay green.
    const QString path = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (!QDir(path).exists()) {
        QSKIP(qPrintable(QStringLiteral("Qt translations path not present in this build (expected in deployed app): ") + path));
    }
}

void TestLanguageManager::testQtTranslationFilesExist()
{
    // Qt 6 ships qtbase_<lang>.qm with real content; qt_<lang>.qm are stub wrappers
    // that windeployqt merges, or that our deploy script replaces with real content.
    // Spot-check two representative languages to confirm the deployed package is complete.
    const QString path = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (!QDir(path).exists()) {
        QSKIP(qPrintable(QStringLiteral("Qt translations path not present in this build (expected in deployed app): ") + path));
    }
    QVERIFY2(QFile::exists(path + QStringLiteral("/qtbase_de.qm")),
             qPrintable(QStringLiteral("qtbase_de.qm not found in Qt translations path: ") + path));
    QVERIFY2(QFile::exists(path + QStringLiteral("/qtbase_pt_BR.qm")),
             qPrintable(QStringLiteral("qtbase_pt_BR.qm not found in Qt translations path: ") + path));
}

void TestLanguageManager::testQtTranslatorIsLoadable()
{
    // Load qtbase_de directly (not the stub qt_de) to verify the path contains
    // real translation content and that QTranslator can read it.
    const QString path = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (!QDir(path).exists()) {
        QSKIP(qPrintable(QStringLiteral("Qt translations path not present in this build (expected in deployed app): ") + path));
    }
    QTranslator translator;
    QVERIFY2(translator.load(QStringLiteral("qtbase_de"), path),
             qPrintable(QStringLiteral("QTranslator::load(qtbase_de) failed from: ") + path));
    QVERIFY2(!translator.isEmpty(),
             "Loaded Qt German translator is empty — translation file may be a stub");
}

void TestLanguageManager::testDisplayNamePtBrUsesPortugueseBrazilWithCountrySuffix()
{
    // pt_BR gets its own QLocale(Portuguese, Brazil) override (LanguageManager.cpp) rather
    // than the generic QLocale(langCode) construction, and its underscore also triggers the
    // "(territory)" suffix -- covers both branches at once.
    LanguageManager manager;
    QCOMPARE(manager.displayName("pt_BR"), QStringLiteral("Português (Brasil)"));
}

void TestLanguageManager::testDisplayNameWithCountrySuffixAppendsTerritory()
{
    // A non-pt_BR code with an underscore still gets the "(territory)" suffix, proving that
    // branch isn't special-cased to pt_BR specifically.
    LanguageManager manager;
    QCOMPARE(manager.displayName("zh_Hans"), QStringLiteral("简体中文 (中国)"));
}

void TestLanguageManager::testDisplayNameFallsBackToRawCodeForUnknownLanguage()
{
    // "zz" isn't a real language QLocale recognises (nativeLanguageName() degrades to empty,
    // confirmed empirically), exercising the manual-fallback map's default: langCode itself,
    // capitalized. The four hand-picked fallback entries (bn/fa/he/th) are all now fully
    // supported by this Qt version's own locale data (also confirmed empirically), so they
    // can't be reached this way any more -- this proves the fallback mechanism itself still
    // works for whatever QLocale gap prompted it originally.
    LanguageManager manager;
    QCOMPARE(manager.displayName("zz"), QStringLiteral("Zz"));
}

void TestLanguageManager::testLoadTranslationForNonEnglishLanguageWithoutEmbeddedResource()
{
    // wpanda_de.qm isn't embedded in this test binary (see testAvailableLanguages()), so
    // QResource(qmFile).isValid() is false here and loadTranslation() falls straight through
    // to translationChanged() without installing anything -- still real behavior worth
    // pinning, since every previous test only ever passed "en" or an empty string.
    LanguageManager manager;
    QSignalSpy translationChangedSpy(&manager, &LanguageManager::translationChanged);

    manager.loadTranslation("de");

    QCOMPARE(Settings::language(), QStringLiteral("de"));
    QCOMPARE(translationChangedSpy.count(), 1);
}

void TestLanguageManager::testFlagIconReturnsMappedIconForKnownLanguage()
{
    LanguageManager manager;
    QCOMPARE(manager.flagIcon("de"), QStringLiteral(":/Interface/Locale/german.svg"));
    QCOMPARE(manager.flagIcon("pt_BR"), QStringLiteral(":/Interface/Locale/brasil.svg"));
}

void TestLanguageManager::testFlagIconFallsBackToDefaultForUnknownLanguage()
{
    LanguageManager manager;
    QCOMPARE(manager.flagIcon("zz"), QStringLiteral(":/Interface/Locale/default.svg"));
}

void TestLanguageManager::testTranslatableStringsMatchGolden()
{
    // Every (context, source) pair the translatable_strings_lupdate target extracts into the build directory, sorted
    // and unique. The target is not built by default, so the test skips until it has run, unless the variable that CI
    // sets on the job that extracts the strings makes its absence a failure.
    const QString catalog = QCoreApplication::applicationDirPath() + "/translatable_strings.ts";
    if (!QFile::exists(catalog)) {
        const QString missing = "translatable_strings.ts is missing: build the translatable_strings_lupdate target first";
        if (!qEnvironmentVariableIsEmpty("WIREDPANDA_REQUIRE_STRINGS_CATALOG")) {
            QFAIL(qPrintable(missing));
        }
        QSKIP(qPrintable(missing));
    }
    // A catalog older than this binary predates the strings the binary was built with: a string changed since the
    // catalog was extracted would otherwise be compared as if it were current.
    QVERIFY2(QFileInfo(catalog).lastModified() >= QFileInfo(QCoreApplication::applicationFilePath()).lastModified(),
             "translatable_strings.ts is older than this test binary: rebuild translatable_strings_lupdate");

    QFile file(catalog);
    QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(QString("Could not open %1").arg(catalog)));

    QSet<QString> pairs;
    QString context;
    QXmlStreamReader xml(&file);
    while (!xml.atEnd()) {
        xml.readNext();
        if (!xml.isStartElement()) {
            continue;
        }
        if (xml.name() == QLatin1String("name")) {
            context = xml.readElementText();
        } else if (xml.name() == QLatin1String("source")) {
            // A source may span lines or end in spaces; both are escaped so each pair stays on one
            // line of the golden, with no trailing whitespace.
            QString text = xml.readElementText().replace('\n', QLatin1String("\\n"));
            QString spaces;
            while (text.endsWith(' ')) {
                text.chop(1);
                spaces += QLatin1String("\\s");
            }
            pairs.insert(context + '\t' + text + spaces);
        }
    }
    QVERIFY2(!xml.hasError(), qPrintable(xml.errorString()));

    QStringList lines(pairs.cbegin(), pairs.cend());
    lines.sort();
    const QString golden = QString(QUOTE(CURRENTDIR)) + "/Integration/TranslatableStrings/strings.txt";
    const QString mismatch = TestUtils::compareWithGolden(golden, lines.join('\n') + '\n');
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void TestLanguageManager::testContextMacroMessagesAreMarkedForTranslation()
{
    // lupdate does not read PANDACEPTION_WITH_CONTEXT(), so a message it throws reaches the catalogs only when its site
    // marks it with QT_TRANSLATE_NOOP(), in the context the macro translates it in.
    static const QRegularExpression thrown(R"(throw\s+PANDACEPTION_WITH_CONTEXT\()");
    static const QRegularExpression marked(
        R"re(throw\s+PANDACEPTION_WITH_CONTEXT\(\s*"(\w+)",\s*QT_TRANSLATE_NOOP\(\s*"\1",)re");

    int sites = 0;
    QStringList unmarked;
    for (const QString &folder : QStringList{"App", "MCP/Server"}) {
        QDirIterator it(QString(QUOTE(CURRENTDIR)) + "/../" + folder, {"*.cpp", "*.h"}, QDir::Files,
                        QDirIterator::Subdirectories);
        while (it.hasNext()) {
            QFile file(it.next());
            QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(file.fileName()));
            const QString source = QString::fromUtf8(file.readAll());
            for (auto match = thrown.globalMatch(source); match.hasNext();) {
                const auto start = match.next().capturedStart();
                ++sites;
                if (!marked.match(source, start, QRegularExpression::NormalMatch,
                                  QRegularExpression::AnchorAtOffsetMatchOption).hasMatch()) {
                    unmarked << QString("%1:%2").arg(it.fileName()).arg(source.left(start).count('\n') + 1);
                }
            }
        }
    }
    QVERIFY2(sites > 0, "no site found: the scan reads the wrong place");
    QVERIFY2(unmarked.isEmpty(), qPrintable("Not marked with QT_TRANSLATE_NOOP(): " + unmarked.join(", ")));
}
