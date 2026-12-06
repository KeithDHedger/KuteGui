/*
 *
 * ©K. D. Hedger. Sat  5 Dec 16:43:36 GMT 2026 keithdhedger@gmail.com

 * This file (Utility.cpp) is part of KUTEGui.

 * KUTEGui is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * KUTEGui is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with KUTEGui.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "Utility.h"

UtilityClass::~UtilityClass()
{
}

UtilityClass::UtilityClass()
{
}

QString UtilityClass::titleCaseString(QString str)
{
	QStringList words;
	words=str.toLower().split(QLatin1Char(' '),Qt::SkipEmptyParts);
	for(QString &word:words)
		word[0]=word[0].toTitleCase();

	return(words.join(QLatin1Char(' ')));
}

void UtilityClass::connectCBByName(QStringView name,CC_Callback cb)
{
	this->cbByName[qHash(name)]=cb;
}

void UtilityClass::triggerCallbackByName(QStringView name,QString txt)
{
	if(this->cbByName.contains(qHash(name)))
		this->cbByName[qHash(name)](txt);
}

bool UtilityClass::eventFilter(QObject *watched,QEvent *event)
{
	if(event->type() == QEvent::DragEnter)
		{
			QDragEnterEvent *dragEvent=static_cast<QDragEnterEvent*>(event);
			if(dragEvent->mimeData()->hasUrls())
				{
					dragEvent->acceptProposedAction();
					return true;
				}
		}

	if(event->type()==QEvent::Drop)
		{
			QDropEvent *dropEvent=static_cast<QDropEvent*>(event);
			if(dropEvent->mimeData()->hasUrls())
				{
					const QList<QUrl> urls=dropEvent->mimeData()->urls();
					for(const QUrl &url : urls)
						this->triggerCallbackByName(QStringLiteral("droppedurl"),url.toString());

					dropEvent->acceptProposedAction();
					return true;
				}
		}

	return QObject::eventFilter(watched, event);
}