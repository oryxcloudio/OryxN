#pragma once

#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QPushButton>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

class OryxNSupportDialog : public QDialog {
public:
    explicit OryxNSupportDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Support OryxN");
        setMinimumWidth(480);
        setModal(true);

        setStyleSheet(
            "QDialog { background-color: #111216; color: #F2F4F8; }"
            "QLabel#Title { font-size: 18px; font-weight: 700; color: #FFFFFF; }"
            "QLabel#Sub { font-size: 12px; color: #A0A6B4; }"
            "QFrame#Card { background-color: #1A1C22; border: 1px solid #2D313B; border-radius: 10px; }"
            "QLabel#Coin { font-size: 13px; font-weight: 700; color: #E2E6EE; }"
            "QLineEdit { background-color: #101216; color: #D8DEE9; border: 1px solid #2D313B; "
            "border-radius: 6px; padding: 7px 9px; font-family: Consolas, Menlo, monospace; font-size: 12px; }"
            "QPushButton { background-color: #262A34; color: #FFFFFF; border: 1px solid #3A404E; "
            "border-radius: 6px; padding: 7px 14px; font-weight: 600; }"
            "QPushButton:hover { background-color: #343A47; border-color: #6B7489; }"
            "QPushButton#Primary { background-color: #E5E7EB; color: #111216; border: none; }"
            "QPushButton#Primary:hover { background-color: #FFFFFF; }"
        );

        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(20, 20, 20, 20);
        root->setSpacing(14);

        auto *title = new QLabel("Support OryxN v3.3.3", this);
        title->setObjectName("Title");
        root->addWidget(title);

        auto *sub = new QLabel("If you enjoy using OryxN, you can support development via crypto:", this);
        sub->setObjectName("Sub");
        sub->setWordWrap(true);
        root->addWidget(sub);

        root->addWidget(createWalletCard("TRX (TRON / TRC20)", "TRHTMgUp35azwYKB3HUfYSpUUWUZMeutgf"));
        root->addWidget(createWalletCard("TON (GRAM)", "UQA-cwhNE5ErWmnctjCF0ktdtZMM1PmK5m4v8fehWAkmgjkR"));

        auto *footer = new QHBoxLayout();
        footer->setSpacing(8);

        auto *btnTg = new QPushButton("Telegram", this);
        connect(btnTg, &QPushButton::clicked, this, []() {
            QDesktopServices::openUrl(QUrl("https://t.me/Oryxpln"));
        });

        auto *btnWeb = new QPushButton("Website", this);
        connect(btnWeb, &QPushButton::clicked, this, []() {
            QDesktopServices::openUrl(QUrl("https://oryxcloudbot.seamlesss.ir/"));
        });

        auto *btnGit = new QPushButton("GitHub", this);
        connect(btnGit, &QPushButton::clicked, this, []() {
            QDesktopServices::openUrl(QUrl("https://github.com/oryxcloudio/OryxN"));
        });

        auto *btnClose = new QPushButton("Close", this);
        btnClose->setObjectName("Primary");
        connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);

        footer->addWidget(btnTg);
        footer->addWidget(btnWeb);
        footer->addWidget(btnGit);
        footer->addStretch();
        footer->addWidget(btnClose);
        root->addLayout(footer);
    }

private:
    QFrame *createWalletCard(const QString &coinName, const QString &address) {
        auto *card = new QFrame(this);
        card->setObjectName("Card");
        auto *v = new QVBoxLayout(card);
        v->setContentsMargins(14, 12, 14, 12);
        v->setSpacing(8);

        auto *lbl = new QLabel(coinName, card);
        lbl->setObjectName("Coin");
        v->addWidget(lbl);

        auto *row = new QHBoxLayout();
        row->setSpacing(8);

        auto *edit = new QLineEdit(address, card);
        edit->setReadOnly(true);
        edit->setCursorPosition(0);

        auto *btnCopy = new QPushButton("Copy", card);
        btnCopy->setMinimumWidth(82);

        QPointer<QPushButton> safeBtn(btnCopy);
        connect(btnCopy, &QPushButton::clicked, this, [address, safeBtn]() {
            if (auto *cb = QApplication::clipboard()) {
                cb->setText(address);
            }
            if (safeBtn) {
                safeBtn->setText("Copied!");
                QTimer::singleShot(1600, safeBtn, [safeBtn]() {
                    if (safeBtn) safeBtn->setText("Copy");
                });
            }
        });

        row->addWidget(edit, 1);
        row->addWidget(btnCopy);
        v->addLayout(row);
        return card;
    }
};