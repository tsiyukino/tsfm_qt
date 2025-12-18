#include "homeview.h"
#include <QFrame>

HomeView::HomeView(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void HomeView::setupUI()
{
    setStyleSheet("background-color: #ffffff;");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    
    // Hero section
    QVBoxLayout *heroLayout = new QVBoxLayout();
    heroLayout->setSpacing(16);
    heroLayout->setAlignment(Qt::AlignCenter);
    
    QLabel *titleLabel = new QLabel("Welcome to File Manager", this);
    titleLabel->setStyleSheet(
        "font-size: 48px;"
        "font-weight: bold;"
        "color: #333333;"
        "margin-bottom: 16px;"
    );
    titleLabel->setAlignment(Qt::AlignCenter);
    heroLayout->addWidget(titleLabel);
    
    QLabel *subtitleLabel = new QLabel("Organize and manage your files with ease", this);
    subtitleLabel->setStyleSheet(
        "font-size: 20px;"
        "color: #666666;"
    );
    subtitleLabel->setAlignment(Qt::AlignCenter);
    heroLayout->addWidget(subtitleLabel);
    
    mainLayout->addLayout(heroLayout);
    mainLayout->addSpacing(60);
    
    // Features section
    QHBoxLayout *featuresLayout = new QHBoxLayout();
    featuresLayout->setSpacing(32);
    
    // Feature 1
    QVBoxLayout *feature1 = new QVBoxLayout();
    feature1->setAlignment(Qt::AlignCenter);
    
    QLabel *icon1 = new QLabel("📁", this);
    icon1->setStyleSheet("font-size: 64px;");
    icon1->setAlignment(Qt::AlignCenter);
    feature1->addWidget(icon1);
    
    QLabel *title1 = new QLabel("Multi-Project Support", this);
    title1->setStyleSheet("font-size: 20px; font-weight: 600; color: #333333; margin-top: 16px;");
    title1->setAlignment(Qt::AlignCenter);
    feature1->addWidget(title1);
    
    QLabel *desc1 = new QLabel("Manage files for multiple projects in one place", this);
    desc1->setStyleSheet("font-size: 14px; color: #666666; margin-top: 8px;");
    desc1->setAlignment(Qt::AlignCenter);
    desc1->setWordWrap(true);
    desc1->setMaximumWidth(250);
    feature1->addWidget(desc1);
    
    QFrame *card1 = new QFrame(this);
    card1->setLayout(feature1);
    card1->setStyleSheet(
        "QFrame {"
        "    background-color: #ffffff;"
        "    border-radius: 12px;"
        "    border: 1px solid #e0e0e0;"
        "    padding: 32px;"
        "}"
    );
    card1->setMinimumSize(250, 300);
    featuresLayout->addWidget(card1);
    
    // Feature 2
    QVBoxLayout *feature2 = new QVBoxLayout();
    feature2->setAlignment(Qt::AlignCenter);
    
    QLabel *icon2 = new QLabel("🏷️", this);
    icon2->setStyleSheet("font-size: 64px;");
    icon2->setAlignment(Qt::AlignCenter);
    feature2->addWidget(icon2);
    
    QLabel *title2 = new QLabel("Easy Organization", this);
    title2->setStyleSheet("font-size: 20px; font-weight: 600; color: #333333; margin-top: 16px;");
    title2->setAlignment(Qt::AlignCenter);
    feature2->addWidget(title2);
    
    QLabel *desc2 = new QLabel("Categories, tags, and notes to keep everything organized", this);
    desc2->setStyleSheet("font-size: 14px; color: #666666; margin-top: 8px;");
    desc2->setAlignment(Qt::AlignCenter);
    desc2->setWordWrap(true);
    desc2->setMaximumWidth(250);
    feature2->addWidget(desc2);
    
    QFrame *card2 = new QFrame(this);
    card2->setLayout(feature2);
    card2->setStyleSheet(
        "QFrame {"
        "    background-color: #ffffff;"
        "    border-radius: 12px;"
        "    border: 1px solid #e0e0e0;"
        "    padding: 32px;"
        "}"
    );
    card2->setMinimumSize(250, 300);
    featuresLayout->addWidget(card2);
    
    // Feature 3
    QVBoxLayout *feature3 = new QVBoxLayout();
    feature3->setAlignment(Qt::AlignCenter);
    
    QLabel *icon3 = new QLabel("⚙️", this);
    icon3->setStyleSheet("font-size: 64px;");
    icon3->setAlignment(Qt::AlignCenter);
    feature3->addWidget(icon3);
    
    QLabel *title3 = new QLabel("Quick Toggle", this);
    title3->setStyleSheet("font-size: 20px; font-weight: 600; color: #333333; margin-top: 16px;");
    title3->setAlignment(Qt::AlignCenter);
    feature3->addWidget(title3);
    
    QLabel *desc3 = new QLabel("Enable or disable files with a single click", this);
    desc3->setStyleSheet("font-size: 14px; color: #666666; margin-top: 8px;");
    desc3->setAlignment(Qt::AlignCenter);
    desc3->setWordWrap(true);
    desc3->setMaximumWidth(250);
    feature3->addWidget(desc3);
    
    QFrame *card3 = new QFrame(this);
    card3->setLayout(feature3);
    card3->setStyleSheet(
        "QFrame {"
        "    background-color: #ffffff;"
        "    border-radius: 12px;"
        "    border: 1px solid #e0e0e0;"
        "    padding: 32px;"
        "}"
    );
    card3->setMinimumSize(250, 300);
    featuresLayout->addWidget(card3);
    
    mainLayout->addLayout(featuresLayout);
    mainLayout->addSpacing(60);
    
    // Hint
    QLabel *hintLabel = new QLabel("Select a project from the sidebar to get started", this);
    hintLabel->setStyleSheet(
        "font-size: 16px;"
        "color: #667eea;"
        "padding: 24px;"
        "background-color: rgba(103, 126, 234, 0.1);"
        "border-radius: 12px;"
        "border: 2px dashed rgba(103, 126, 234, 0.3);"
    );
    hintLabel->setAlignment(Qt::AlignCenter);
    hintLabel->setMaximumWidth(600);
    mainLayout->addWidget(hintLabel, 0, Qt::AlignCenter);
}
