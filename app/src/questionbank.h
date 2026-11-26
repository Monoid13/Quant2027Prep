#pragma once

#include <QAbstractListModel>
#include <QHash>
#include <QJsonObject>
#include <QStringList>
#include <QVariantMap>
#include <QVector>
#include <QtQml/qqmlregistration.h>

struct QuestionItem {
    QString id;
    QString category;
    QString difficulty;
    QString source;
    QString question;
    QString answer;
    QString solution;
    QStringList tags;
    bool userAdded = false;
};

// Interview question bank. Questions come from the bundled data/questions.json
// (compiled into the app) plus questions the user adds or imports on-device.
class QuestionBank : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(int totalCount READ totalCount NOTIFY countChanged)
    Q_PROPERTY(int solvedCount READ solvedCount NOTIFY progressChanged)
    Q_PROPERTY(QStringList categories READ categories NOTIFY countChanged)
    Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY filterChanged)
    Q_PROPERTY(QString categoryFilter READ categoryFilter WRITE setCategoryFilter NOTIFY filterChanged)
    Q_PROPERTY(QString difficultyFilter READ difficultyFilter WRITE setDifficultyFilter NOTIFY filterChanged)
    Q_PROPERTY(QString statusFilter READ statusFilter WRITE setStatusFilter NOTIFY filterChanged)

public:
    enum Role {
        IdRole = Qt::UserRole + 1,
        CategoryRole,
        DifficultyRole,
        SourceRole,
        QuestionRole,
        AnswerRole,
        SolutionRole,
        TagsRole,
        UserAddedRole,
        StatusRole,
    };
    Q_ENUM(Role)

    explicit QuestionBank(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const { return static_cast<int>(visible_.size()); }
    int totalCount() const { return static_cast<int>(items_.size()); }
    int solvedCount() const;
    QStringList categories() const;

    QString searchText() const { return searchText_; }
    void setSearchText(const QString& text);
    QString categoryFilter() const { return categoryFilter_; }
    void setCategoryFilter(const QString& category);
    QString difficultyFilter() const { return difficultyFilter_; }
    void setDifficultyFilter(const QString& difficulty);
    QString statusFilter() const { return statusFilter_; }
    void setStatusFilter(const QString& status);

    Q_INVOKABLE QVariantMap get(const QString& id) const;
    Q_INVOKABLE QString randomId(const QString& excludeId = QString()) const;
    Q_INVOKABLE QString nextId(const QString& currentId) const;

    // Returns an empty string on success, otherwise a validation message.
    Q_INVOKABLE QString addQuestion(const QVariantMap& fields);
    Q_INVOKABLE QString updateQuestion(const QString& id, const QVariantMap& fields);
    Q_INVOKABLE bool removeQuestion(const QString& id);
    Q_INVOKABLE QString importJson(const QString& json);
    Q_INVOKABLE QString exportJson(bool userOnly = true) const;
    Q_INVOKABLE void copyToClipboard(const QString& text) const;
    Q_INVOKABLE QString clipboardText() const;

    Q_INVOKABLE QString status(const QString& id) const { return progress_.value(id); }
    Q_INVOKABLE void setStatus(const QString& id, const QString& status);
    Q_INVOKABLE void resetProgress();
    // Numeric answers are compared exactly (1/2 == 0.5); text answers case-insensitively.
    Q_INVOKABLE bool checkAnswer(const QString& id, const QString& attempt) const;

    Q_INVOKABLE void reload();
    Q_INVOKABLE QString storagePath() const;

signals:
    void countChanged();
    void filterChanged();
    void progressChanged();

private:
    static QVector<QuestionItem> parseQuestions(const QByteArray& json, bool userAdded, QString* error);
    static QJsonObject toJson(const QuestionItem& item);
    static QString makeId(const QuestionItem& item);
    static QuestionItem fromFields(const QVariantMap& fields);

    int indexOf(const QString& id) const;
    bool matches(const QuestionItem& item) const;
    void rebuild();
    void saveUserQuestions() const;
    void loadProgress();
    void saveProgress() const;
    QString dataDir() const;

    QVector<QuestionItem> items_;
    QVector<int> visible_;
    QHash<QString, QString> progress_;
    QString searchText_;
    QString categoryFilter_;
    QString difficultyFilter_;
    QString statusFilter_;
};
