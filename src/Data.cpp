#include "Data.h"

#include <QBuffer>
#include <QDateTime>
#include <QImageReader>
#include <QLocale>
#include <QStringConverter>
#include <QFile>
#include <QRegularExpression>
#include <QIODevice>
#include <QTextStream>

#include <algorithm>
#include <optional>

// Note that these aren't all possible BOMs. But they are probably the most common ones.
// The size is needed at least for the ones with character zero in them.
static const QByteArray bom3("\xEF\xBB\xBF", 3);
static const QByteArray bom2a("\xFE\xFF", 2);
static const QByteArray bom2b("\xFF\xFE", 2);
static const QByteArray bom4a("\x00\x00\xFE\xFF", 4);
static const QByteArray bom4b("\xFF\xFE\x00\x00", 4);

bool isTextOnly(QByteArray data, const QString& encoding, bool quickTest)
{
    // If the data starts with a Unicode BOM, we can use detection provided by QStringConverter.
    if(startsWithBom(data)) {
        std::optional<QStringConverter::Encoding> expected = encoding.isEmpty() ?
            std::optional<QStringConverter::Encoding>(QStringConverter::Utf8) :
            QStringConverter::encodingForName(encoding.toUtf8().constData());
        std::optional<QStringConverter::Encoding> detected = QStringConverter::encodingForData(data);
        return expected && detected && *expected == *detected;
    }

    // Truncate to the first few bytes for quick testing
    QByteArray::size_type testSize = quickTest? std::min(QByteArray::size_type(512), data.size()) : data.size();

    // If the quick test has been requested and we have to truncate the string, we have to use
    // an approach where truncated multibyte characters are not interpreted as invalid characters.
    if(quickTest && data.size() > testSize) {

        // We can assume that the default encoding (UTF-8) and all the ISO-8859
        // cannot contain character zero.
        // This has to be checked explicitly because toUnicode() is using zero as
        // a terminator for these encodings.
        if((encoding.isEmpty() || encoding.startsWith("ISO-8859")) && data.contains('\0'))
            return false;

        QStringDecoder decoder = encoding.isEmpty() ? QStringDecoder(QStringConverter::Utf8) : QStringDecoder(encoding.toUtf8().constData());
        if(!decoder.isValid())
            return false;
        QString decoded = decoder.decode(QByteArrayView(data.constData(), testSize));
        Q_UNUSED(decoded)
        return !decoder.hasError();
    } else {
        // Convert to Unicode if necessary
        data = decodeString(data, encoding);
        QString text (data);
        bool isPrintable = true;
        for(QChar character : text) {
            if(character.isNonCharacter() || (character.category() == QChar::Other_Control && !character.isSpace())) {
                isPrintable = false;
                break;
            }
        }
        // Perform check
        return isPrintable && text.toUtf8() == data;
    }
}

bool isTextOnlyFile(const QString& fileName)
{
    QFile file(fileName);
    if (file.open(QFile::ReadOnly)) {
        QByteArray data = file.read(512);
        return !data.isEmpty() && isTextOnly(data);
    } else {
        return false;
    }
}

bool containsRightToLeft(const QString& text) {

    for(QChar ch : text) {
        switch(ch.direction()) {
        case QChar::DirR:
        case QChar::DirAL:
        case QChar::DirRLE:
        case QChar::DirRLO:
        case QChar::DirRLI:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool startsWithBom(const QByteArray& data)
{
    if(data.startsWith(bom3) ||
            data.startsWith(bom2a) || data.startsWith(bom2b) ||
            data.startsWith(bom4a) || data.startsWith(bom4b))
    return true;
    else
        return false;
}

QByteArray removeBom(QByteArray& data)
{
    if(data.startsWith(bom3))
    {
        QByteArray bom = data.left(3);
        data.remove(0, 3);
        return bom;
    } else if(data.startsWith(bom2a) || data.startsWith(bom2b)) {
        QByteArray bom = data.left(2);
        data.remove(0, 2);
        return bom;
    } else if(data.startsWith(bom4a) || data.startsWith(bom4b)) {
        QByteArray bom = data.left(4);
        data.remove(0, 4);
        return bom;
    } else {
        return QByteArray();
    }
}

QString isImageData(const QByteArray& data)
{
    // Check if it's an image. First do a quick test by calling canRead() which only checks the first couple of bytes or so. Only if
    // that returned true, do a more sophisticated test of the data. This way we get both, good performance and proper data checking.
    QBuffer imageBuffer(const_cast<QByteArray*>(&data));
    QImageReader readerBuffer(&imageBuffer);
    QString imageFormat = readerBuffer.format();
    if(readerBuffer.canRead() && !readerBuffer.read().isNull())
        return imageFormat;
    else
        return QString();
}

QStringList toStringList(const QList<QByteArray>& list) {
    QStringList strings;
    for (const QByteArray &item : list) {
        strings.append(QString::fromUtf8(item));
    }
    return strings;
}

bool isEncodingSupported(const QString& encoding)
{
    return QStringDecoder(encoding.toUtf8().constData()).isValid();
}

QStringList availableEncodings()
{
    // QStringConverter cannot enumerate its codecs, so probe a list of common encodings.
    static const char* const candidates[] = {
        "UTF-8", "UTF-16", "UTF-16LE", "UTF-16BE", "UTF-32", "UTF-32LE", "UTF-32BE", "Latin1", "System",
        "ISO-8859-1", "ISO-8859-2", "ISO-8859-3", "ISO-8859-4", "ISO-8859-5", "ISO-8859-6", "ISO-8859-7",
        "ISO-8859-8", "ISO-8859-9", "ISO-8859-10", "ISO-8859-13", "ISO-8859-14", "ISO-8859-15", "ISO-8859-16",
        "windows-1250", "windows-1251", "windows-1252", "windows-1253", "windows-1254", "windows-1255",
        "windows-1256", "windows-1257", "windows-1258", "KOI8-R", "KOI8-U", "IBM437", "IBM850", "IBM866",
        "Big5", "Big5-HKSCS", "GBK", "GB18030", "EUC-JP", "EUC-KR", "Shift_JIS", "ISO-2022-JP", "TIS-620"
    };
    QStringList result;
    for(const char* name : candidates)
        if(QStringDecoder(name).isValid())
            result << QString::fromLatin1(name);
    return result;
}

QByteArray encodeString(const QByteArray& str, const QString& encoding)
{
    if(encoding.isEmpty())
        return str;
    else
    {
        QStringEncoder encoder(encoding.toUtf8().constData());
        if(!encoder.isValid())
            return str;
        return encoder.encode(QString::fromUtf8(str));
    }
}

QByteArray decodeString(const QByteArray& str, const QString& encoding)
{
    if(encoding.isEmpty())
        return str;
    else
    {
        QStringDecoder decoder(encoding.toUtf8().constData());
        if(!decoder.isValid())
            return str;
        return QString(decoder.decode(str)).toUtf8();
    }
}

QString humanReadableSize(unsigned long byteCount)
{
    static const std::vector<QString> units = {"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB", "ZiB"};

    double size = static_cast<double>(byteCount);
    for(const QString& unit : units)
    {
        if(size < 1024.0)
            return QString::number(size, 'f', 2) + " " + unit;

        size /= 1024.0;
    }

    return QString::number(size, 'f', 2) + " YiB";
}

QString isoDateTimeStringToLocalDateTimeString(const QString& date_string)
{
    return QLocale::system().toString(QDateTime::fromString(date_string, Qt::ISODate).toLocalTime(), QLocale::ShortFormat);
}

void removeCommentsFromQuery(QString& query)
{
    // Store the current size so we can easily check later if the string has been changed
    int oldSize = query.size();

    // This implements a simple state machine to strip the query from comments
    QChar quote;
    for(int i=0;i<query.size();i++)
    {
        // Are we in quote state?
        if(quote.isNull())
        {
            // We are currently not in quote state

            // So are we starting a quote?
            if((query.at(i) == '\'' || query.at(i) == '\"' || query.at(i) == '[') && (i == 0 || query.at(i-1) != '\\'))
            {
                // Quoted text is beginning. Switch to the quote state

                quote = query.at(i);
            } else if(query.at(i) == '-' && i+1 < query.size() && query.at(i+1) == '-') {
                // This is an end of line comment. Remove anything till the end of the line or the end of the string if this is the last line

                int pos_next_line_break = query.indexOf('\n', i);
                if(pos_next_line_break == -1)
                    query = query.left(i);
                else
                    query.remove(i, pos_next_line_break - i);       // The \n is left in intentionally
            } else if(query.at(i) == '/' && i+1 < query.size() && query.at(i+1) == '*') {
                // This is a block comment. Remove anything till the end of the block or the end of the string if the block is not closed
                int pos_end_comment = query.indexOf("*/", i);
                if(pos_end_comment == -1)
                    query = query.left(i);
                else
                    query.remove(i, pos_end_comment - i + 2);       // Add 2 to include the */
            }
        } else {
            // We are currently in quote state

            // If this is the closing quote character, switch back to normal state
            if((query.at(i) == quote) && (i == 0 || query.at(i-1) != '\\'))
                quote = QChar(0);
        }
    }

    query = query.trimmed();

    if (oldSize != query.size()) {
        // Remove multiple line breaks that might have been created by deleting comments till the end of the line but not including the line break
        query.replace(QRegularExpression("\\n+"), "\n");

        // Also remove any remaining whitespace at the end of each line
        query.replace(QRegularExpression("[ \t]+\n"), "\n");
    }
}

using BufferRow = std::vector<QByteArray>;

std::vector<BufferRow> parseClipboard(QString clipboard)
{
    // Remove trailing line break from the clipboard text. This is necessary because some applications append an extra
    // line break to the clipboard contents which we would then interpret as regular data, setting the first field of the
    // first row after the paste area to NULL. One problem here is that this breaks for those cases where an empty line at
    // the end of the selection is explicitly copied and the originating application doesn't add an extra line break. However,
    // there are two reasons for favoring this way: 1) Spreadsheet applications seem to add an extra line break and they are
    // probably the main source for pasted data, 2) Having to manually delete on extra field seems to be less problematic than
    // having one extra field deleted without any warning.

    if (clipboard.endsWith("\n"))
        clipboard.chop(1);
    if (clipboard.endsWith("\r"))
        clipboard.chop(1);

    // Make sure there is some data in the clipboard
    std::vector<BufferRow> result;
    if (clipboard.isEmpty())
        return result;

    result.push_back(BufferRow());

    // A quoted field must start at the beginning of a row or just after a tab, and end before a tab, line break, or end of string.
    const static QRegularExpression re(
        "(?:^|(?<=[\t\n]))(\"(?:[^\"]|\"\")*)\"(?=\t|\r?\n|$)|(\t|\r?\n)",
        QRegularExpression::DotMatchesEverythingOption);
    int offset = 0;
    int whitespace_offset = 0;

    const auto nomalize_text = [](QString &&text) {
        const static QRegularExpression re_between_quotes(
            QRegularExpression::anchoredPattern("\".*\""), QRegularExpression::DotMatchesEverythingOption);
        if (re_between_quotes.match(text).hasMatch()) {
            text = text.mid(1, text.length() - 2);
            text.replace("\"\"", "\"");  // replace escaped quotes only inside quoted fields
        }
        text.replace(char(0x01), '\t'); // libreoffice converts "tab" in the text with "SOH(0x01)", convert it back
        return text.toUtf8();
    };

    while (offset >= 0) {
        const QRegularExpressionMatch match = re.match(clipboard, offset);
        const int pos = match.capturedStart(0);
        if (pos < 0) {
            // insert everything that left
            result.back().push_back(nomalize_text(clipboard.mid(whitespace_offset)));
            break;
        }

        if (match.capturedStart(2) < 0) {
            offset = pos + match.capturedLength(1) + 1;
            continue;
        }

        // if two whitespaces in row - that's an empty cell
        if (!(pos - whitespace_offset)) {
            result.back().push_back(QByteArray());
        } else {
            result.back().push_back(nomalize_text(clipboard.mid(whitespace_offset, pos - whitespace_offset)));
        }

        const QString ws = match.captured(2);
        if (ws.endsWith("\n")) {
            // create new row
            result.push_back(BufferRow());
        }

        whitespace_offset = offset = pos + ws.length();
    }

    return result;
}

bool writeAll(QIODevice& device, const char* data, qint64 size)
{
    while(size > 0)
    {
        const qint64 written = device.write(data, size);
        if(written <= 0)
            return false;

        data += written;
        size -= written;
    }

    return true;
}

bool flushStream(QTextStream& stream)
{
    stream.flush();
    return stream.status() == QTextStream::Ok;
}
