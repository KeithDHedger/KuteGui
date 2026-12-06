/*
 *
 * ©K. D. Hedger. Sat  5 Dec 16:43:49 GMT 2026 keithdhedger@gmail.com

 * This file (Utility.h) is part of KUTEGui.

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

#ifndef _UTILITY_
#define _UTILITY_

#include <QObject>
#include <QEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>

class UtilityClass : public QObject
{
	using CC_Callback=std::function<void(QString)>;

	public:
		UtilityClass();
		~UtilityClass();

		void						connectCBByName(QStringView name,CC_Callback cb);
		static QString			titleCaseString(QString str);
		//void DropFilter(QObject *parent=nullptr) : QObject(parent){};

	private:
		QMap<int,CC_Callback>	cbByName;

		bool						eventFilter(QObject *watched,QEvent *event) override;
		void						triggerCallbackByName(QStringView name,QString txt);

};

#endif
