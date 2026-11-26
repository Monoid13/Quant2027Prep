#include "questionbank.h"

#include "quantcore/rational.hpp"

#include <QClipboard>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QSaveFile>
#include <QSet>
#include <QStandardPaths>

namespace {
const QString kBundledPath = QStringLiteral(":/qt/qml/QuantPrep/data/questions.json");

QString field(const QJsonObject& o, const char* key)
{
    return o.value(QLatin1String(key)).toString().trimmed();
}
} // namespace

QuestionBank::QuestionBank(QObject* parent)
    : QAbstractListModel(parent)
{
    reload();
}

QString QuestionBank::dataDir() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir;
}

QString QuestionBank::storagePath() const
{
    return dataDir() + QStringLiteral("/questions.json");
}

void QuestionBank::reload()
{
    beginResetModel();
    items_.clear();

    QFile bundled(kBundledPath);
    if (bundled.open(QIODevice::ReadOnly))
        items_ += parseQuestions(bundled.readAll(), false, nullptr);

    QFile user(storagePath());
    if (user.open(QIODevice::ReadOnly)) {
        QSet<QString> seen;
        for (const QuestionItem& q : items_)
            seen.insert(q.id);
        for (const QuestionItem& q : parseQuestions(user.readAll(), true, nullptr))
            if (!seen.contains(q.id))
                items_.push_back(q);
    }

    loadProgress();
    visible_.clear();
    for (int i = 0; i < items_.size(); ++i)
        if (matches(items_[i]))
            visible_.push_back(i);
    endResetModel();
    emit countChanged();
    emit progressChanged();
}

QVector<QuestionItem> QuestionBank::parseQuestions(const QByteArray& json, bool userAdded, QString* error)
{
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error)
            *error = QStringLiteral("Invalid JSON: %1 (offset %2)").arg(parseError.errorString()).arg(parseError.offset);
        return {};
    }

    QJsonArray array;
    if (doc.isArray())
        array = doc.array();
    else if (doc.isObject() && doc.object().value(QStringLiteral("questions")).isArray())
        array = doc.object().value(QStringLiteral("questions")).toArray();
    else if (doc.isObject())
        array.append(doc.object());

    QVector<QuestionItem> out;
    for (const QJsonValue& v : array) {
        const QJsonObject o = v.toObject();
        QuestionItem q;
        q.question = field(o, "question");
        if (q.question.isEmpty())
            continue;
        q.id = field(o, "id");
        q.category = field(o, "category");
        q.difficulty = field(o, "difficulty");
        q.source = field(o, "source");
        if (q.source.isEmpty())
            q.source = field(o, "firm");
        q.answer = o.value(QStringLiteral("answer")).isDouble()
            ? QString::number(o.value(QStringLiteral("answer")).toDouble(), 'g', 12)
            : field(o, "answer");
        q.solution = field(o, "solution");
        for (const QJsonValue& t : o.value(QStringLiteral("tags")).toArray())
            q.tags << t.toString();
        if (q.category.isEmpty())
            q.category = QStringLiteral("General");
        if (q.id.isEmpty())
            q.id = makeId(q);
        q.userAdded = userAdded;
        out.push_back(q);
    }
    if (error && out.isEmpty())
        *error = QStringLiteral("No questions found. Each question needs at least a \"question\" field.");
    return out;
}

QJsonObject QuestionBank::toJson(const QuestionItem& q)
{
    QJsonObject o;
    o[QStringLiteral("id")] = q.id;
    o[QStringLiteral("category")] = q.category;
    if (!q.difficulty.isEmpty())
        o[QStringLiteral("difficulty")] = q.difficulty;
    if (!q.source.isEmpty())
        o[QStringLiteral("source")] = q.source;
    o[QStringLiteral("question")] = q.question;
    if (!q.answer.isEmpty())
        o[QStringLiteral("answer")] = q.answer;
    if (!q.solution.isEmpty())
        o[QStringLiteral("solution")] = q.solution;
    if (!q.tags.isEmpty())
        o[QStringLiteral("tags")] = QJsonArray::fromStringList(q.tags);
    return o;
}

QString QuestionBank::makeId(const QuestionItem& item)
{
    const QByteArray digest
        = QCryptographicHash::hash(item.question.toUtf8(), QCryptographicHash::Sha1).toHex().left(12);
    return QStringLiteral("q-") + QString::fromLatin1(digest);
}

QuestionItem QuestionBank::fromFields(const QVariantMap& fields)
{
    QuestionItem q;
    q.question = fields.value(QStringLiteral("question")).toString().trimmed();
    q.answer = fields.value(QStringLiteral("answer")).toString().trimmed();
    q.solution = fields.value(QStringLiteral("solution")).toString().trimmed();
    q.category = fields.value(QStringLiteral("category")).toString().trimmed();
    q.difficulty = fields.value(QStringLiteral("difficulty")).toString().trimmed();
    q.source = fields.value(QStringLiteral("source")).toString().trimmed();
    for (const QString& tag : fields.value(QStringLiteral("tags")).toString().split(',', Qt::SkipEmptyParts))
        q.tags << tag.trimmed();
    if (q.category.isEmpty())
        q.category = QStringLiteral("General");
    q.userAdded = true;
    return q;
}

int QuestionBank::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : count();
}

QVariant QuestionBank::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= visible_.size())
        return {};
    const QuestionItem& q = items_[visible_[index.row()]];
    switch (role) {
    case IdRole:
        return q.id;
    case CategoryRole:
        return q.category;
    case DifficultyRole:
        return q.difficulty;
    case SourceRole:
        return q.source;
    case Qt::DisplayRole:
    case QuestionRole:
        return q.question;
    case AnswerRole:
        return q.answer;
    case SolutionRole:
        return q.solution;
    case TagsRole:
        return q.tags;
    case UserAddedRole:
        return q.userAdded;
    case StatusRole:
        return progress_.value(q.id);
    default:
        return {};
    }
}

QHash<int, QByteArray> QuestionBank::roleNames() const
{
    return {
        {IdRole, "questionId"},
        {CategoryRole, "category"},
        {DifficultyRole, "difficulty"},
        {SourceRole, "source"},
        {QuestionRole, "question"},
        {AnswerRole, "answer"},
        {SolutionRole, "solution"},
        {TagsRole, "tags"},
        {UserAddedRole, "userAdded"},
        {StatusRole, "status"},
    };
}

int QuestionBank::solvedCount() const
{
    int n = 0;
    for (const QuestionItem& q : items_)
        if (progress_.value(q.id) == QLatin1String("solved"))
            ++n;
    return n;
}

QStringList QuestionBank::categories() const
{
    QStringList list;
    for (const QuestionItem& q : items_)
        if (!list.contains(q.category))
            list << q.category;
    list.sort(Qt::CaseInsensitive);
    return list;
}

void QuestionBank::setSearchText(const QString& text)
{
    if (text == searchText_)
        return;
    searchText_ = text;
    emit filterChanged();
    rebuild();
}

void QuestionBank::setCategoryFilter(const QString& category)
{
    if (category == categoryFilter_)
        return;
    categoryFilter_ = category;
    emit filterChanged();
    rebuild();
}

void QuestionBank::setDifficultyFilter(const QString& difficulty)
{
    if (difficulty == difficultyFilter_)
        return;
    difficultyFilter_ = difficulty;
    emit filterChanged();
    rebuild();
}

void QuestionBank::setStatusFilter(const QString& status)
{
    if (status == statusFilter_)
        return;
    statusFilter_ = status;
    emit filterChanged();
    rebuild();
}

bool QuestionBank::matches(const QuestionItem& q) const
{
    if (!categoryFilter_.isEmpty() && q.category.compare(categoryFilter_, Qt::CaseInsensitive) != 0)
        return false;
    if (!difficultyFilter_.isEmpty() && q.difficulty.compare(difficultyFilter_, Qt::CaseInsensitive) != 0)
        return false;
    if (!statusFilter_.isEmpty()) {
        const QString s = progress_.value(q.id);
        if (statusFilter_ == QLatin1String("new") ? !s.isEmpty() : s != statusFilter_)
            return false;
    }
    if (!searchText_.trimmed().isEmpty()) {
        const QString needle = searchText_.trimmed();
        const bool hit = q.question.contains(needle, Qt::CaseInsensitive)
            || q.category.contains(needle, Qt::CaseInsensitive) || q.source.contains(needle, Qt::CaseInsensitive)
            || q.tags.join(' ').contains(needle, Qt::CaseInsensitive);
        if (!hit)
            return false;
    }
    return true;
}

void QuestionBank::rebuild()
{
    beginResetModel();
    visible_.clear();
    for (int i = 0; i < items_.size(); ++i)
        if (matches(items_[i]))
            visible_.push_back(i);
    endResetModel();
    emit countChanged();
}

int QuestionBank::indexOf(const QString& id) const
{
    for (int i = 0; i < items_.size(); ++i)
        if (items_[i].id == id)
            return i;
    return -1;
}

QVariantMap QuestionBank::get(const QString& id) const
{
    const int i = indexOf(id);
    if (i < 0)
        return {};
    const QuestionItem& q = items_[i];
    return {
        {QStringLiteral("questionId"), q.id},
        {QStringLiteral("category"), q.category},
        {QStringLiteral("difficulty"), q.difficulty},
        {QStringLiteral("source"), q.source},
        {QStringLiteral("question"), q.question},
        {QStringLiteral("answer"), q.answer},
        {QStringLiteral("solution"), q.solution},
        {QStringLiteral("tags"), q.tags.join(QStringLiteral(", "))},
        {QStringLiteral("userAdded"), q.userAdded},
        {QStringLiteral("status"), progress_.value(q.id)},
    };
}

QString QuestionBank::randomId(const QString& excludeId) const
{
    if (visible_.isEmpty())
        return {};
    if (visible_.size() == 1)
        return items_[visible_.front()].id;
    for (int attempt = 0; attempt < 10; ++attempt) {
        const int pick = visible_[QRandomGenerator::global()->bounded(static_cast<int>(visible_.size()))];
        if (items_[pick].id != excludeId)
            return items_[pick].id;
    }
    return items_[visible_.front()].id;
}

QString QuestionBank::nextId(const QString& currentId) const
{
    if (visible_.isEmpty())
        return {};
    const int current = indexOf(currentId);
    const int pos = static_cast<int>(visible_.indexOf(current));
    return items_[visible_[(pos + 1) % visible_.size()]].id;
}

QString QuestionBank::addQuestion(const QVariantMap& fields)
{
    QuestionItem q = fromFields(fields);
    if (q.question.isEmpty())
        return QStringLiteral("The question text is required.");
    q.id = makeId(q);
    if (indexOf(q.id) >= 0)
        return QStringLiteral("This question is already in the bank.");
    items_.push_back(q);
    saveUserQuestions();
    rebuild();
    return {};
}

QString QuestionBank::updateQuestion(const QString& id, const QVariantMap& fields)
{
    const int i = indexOf(id);
    if (i < 0)
        return QStringLiteral("Question not found.");
    if (!items_[i].userAdded)
        return QStringLiteral("Bundled questions are read-only. Edit data/questions.json instead.");
    QuestionItem q = fromFields(fields);
    if (q.question.isEmpty())
        return QStringLiteral("The question text is required.");
    q.id = id;
    items_[i] = q;
    saveUserQuestions();
    rebuild();
    return {};
}

bool QuestionBank::removeQuestion(const QString& id)
{
    const int i = indexOf(id);
    if (i < 0 || !items_[i].userAdded)
        return false;
    items_.removeAt(i);
    progress_.remove(id);
    saveUserQuestions();
    saveProgress();
    rebuild();
    emit progressChanged();
    return true;
}

QString QuestionBank::importJson(const QString& json)
{
    QString error;
    const QVector<QuestionItem> incoming = parseQuestions(json.toUtf8(), true, &error);
    if (incoming.isEmpty())
        return error;

    int added = 0;
    int duplicates = 0;
    for (const QuestionItem& q : incoming) {
        if (indexOf(q.id) >= 0) {
            ++duplicates;
            continue;
        }
        items_.push_back(q);
        ++added;
    }
    saveUserQuestions();
    rebuild();
    QString message = QStringLiteral("Imported %1 question%2.").arg(added).arg(added == 1 ? "" : "s");
    if (duplicates)
        message += QStringLiteral(" Skipped %1 already in the bank.").arg(duplicates);
    return message;
}

QString QuestionBank::exportJson(bool userOnly) const
{
    QJsonArray array;
    for (const QuestionItem& q : items_)
        if (!userOnly || q.userAdded)
            array.append(toJson(q));
    QJsonObject root;
    root[QStringLiteral("version")] = 1;
    root[QStringLiteral("questions")] = array;
    return QString::fromUtf8(QJsonDocument(root).toJson(QJsonDocument::Indented));
}

void QuestionBank::copyToClipboard(const QString& text) const
{
    if (QClipboard* clipboard = QGuiApplication::clipboard())
        clipboard->setText(text);
}

QString QuestionBank::clipboardText() const
{
    if (QClipboard* clipboard = QGuiApplication::clipboard())
        return clipboard->text();
    return {};
}

void QuestionBank::saveUserQuestions() const
{
    QSaveFile file(storagePath());
    if (!file.open(QIODevice::WriteOnly))
        return;
    file.write(exportJson(true).toUtf8());
    file.commit();
}

void QuestionBank::setStatus(const QString& id, const QString& status)
{
    if (progress_.value(id) == status)
        return;
    if (status.isEmpty())
        progress_.remove(id);
    else
        progress_[id] = status;
    saveProgress();

    const int item = indexOf(id);
    const int row = static_cast<int>(visible_.indexOf(item));
    if (row >= 0)
        emit dataChanged(index(row), index(row), {StatusRole});
    emit progressChanged();
}

void QuestionBank::resetProgress()
{
    progress_.clear();
    saveProgress();
    if (!visible_.isEmpty())
        emit dataChanged(index(0), index(static_cast<int>(visible_.size()) - 1), {StatusRole});
    emit progressChanged();
}

bool QuestionBank::checkAnswer(const QString& id, const QString& attempt) const
{
    const int i = indexOf(id);
    if (i < 0 || items_[i].answer.isEmpty())
        return false;
    const QString expected = items_[i].answer.trimmed();
    const QString given = attempt.trimmed();
    const auto a = qp::Rational::parse(expected.toStdString());
    const auto b = qp::Rational::parse(given.toStdString());
    if (a && b)
        return *a == *b;
    return expected.compare(given, Qt::CaseInsensitive) == 0;
}

void QuestionBank::loadProgress()
{
    progress_.clear();
    QFile file(dataDir() + QStringLiteral("/progress.json"));
    if (!file.open(QIODevice::ReadOnly))
        return;
    const QJsonObject o = QJsonDocument::fromJson(file.readAll()).object();
    for (auto it = o.begin(); it != o.end(); ++it)
        progress_.insert(it.key(), it.value().toString());
}

void QuestionBank::saveProgress() const
{
    QJsonObject o;
    for (auto it = progress_.begin(); it != progress_.end(); ++it)
        o[it.key()] = it.value();
    QSaveFile file(dataDir() + QStringLiteral("/progress.json"));
    if (!file.open(QIODevice::WriteOnly))
        return;
    file.write(QJsonDocument(o).toJson(QJsonDocument::Compact));
    file.commit();
}
