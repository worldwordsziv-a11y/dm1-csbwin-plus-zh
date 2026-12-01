#include "stdafx.h"
#include <stdio.h>
#include "UI.h"
//#include "Objects.h"
#include "Dispatch.h"
#include "CSB.h"


typedef char *pCH;
typedef pCH *ppCH;


class XTABL
{
  int m_numXlate[32];  // indexed on first character & 0x1f
  ppCH m_english[32];
  ppCH m_language[32];
public:
  void Clear(void);
  XTABL(void);
  ~XTABL(void);
  void AddTranslation(const char *s1, const char *s2, int numLine);
  const char *Translate(const char *text);
  void Visit(void (*visitor)(void *, const char *, const char *), void *context) const;
  int EscapeCopy(char *dest, const char *src, int len);
};

XTABL::XTABL(void)
{
  int i;
  for (i=0; i<32; i++)
  {
    m_numXlate[i] = 0;
    m_english[i] = NULL;
    m_language[i] = NULL;
  };
}

XTABL::~XTABL(void)
{
  Clear();
}

void XTABL::Clear(void)
{
  int i;
  for (i=0; i<32; i++)
  {
    int j;
    for (j=0; j<m_numXlate[i]; j++)
    {
      if (m_english[i][j] != NULL) free(m_english[i][j]);
      m_english[i][j] = NULL;
      if (m_language[i][j] != NULL) free(m_language[i][j]);
      m_language[i][j] = 0;
    };
    if (m_english[i]  != NULL) free(m_english[i]);
    m_english[i] = NULL;
    if (m_language[i] != NULL) free(m_language[i]);
    m_language[i] = NULL;
    m_numXlate[i] = 0;
  };
}

static char* removeAccented( char* str ) {
    char *p = str;
    if (!strncmp(str,"Sant",4))
	printf("yes\n");
    while ( (*p)!=0 ) {
        const char*
        //   "ÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏÐÑÒÓÔÕÖ×ØÙÚÛÜÝÞßàáâãäåæçèéêëìíîïðñòóôõö÷øùúûüýþÿ"
        tr = "AAAAAAECEEEEIIIIDNOOOOOx0UUUUYPsaaaaaaeceeeeiiiiOnooooo/0uuuuypy";
        unsigned char ch = (*p);
        if ( ch ==0xc3 ) {
	    memmove(p, p+1, strlen(p));
	    ch = *p;
            (*p) = tr[ ch-0x80 ];
        }
        ++p; // http://stackoverflow.com/questions/14094621/
	     // Actually the code in stackoverflow was bad, it didn't include the memmove, but it gave me a good idea on how to do it...
	     // the guy who posted that probably didn't test it!
    }
    return str;
}

int XTABL::EscapeCopy(char *dest, const char *src, int len)
{
  // Change \n to 0x0A
  int i, j;
  for (i=0, j=0; j<len; i++, j++)
  {
    dest[j] = src[i];
    if (src[i] == '\\')
    {
      if (i < len-1)
      {
        if (src[i+1] == 'n')
        {
          dest[j] = 0x0A;
          i++;
          len--;
        }
      }
    }
  }
  return len;
}

void XTABL::AddTranslation(const char *s1, const char *s2, int numLine)
{
  char *S1 = strdup(s1);
  if (S1 == NULL) return;
  char *S2 = strdup(s2);
  if (S2 == NULL) {free(S1); return;};
  i32 len1 = EscapeCopy(S1, s1, strlen(s1)+1);
  EscapeCopy(S2, s2, strlen(s2)+1);
  // The translated text should be uppercase and without accents for now
  // hopefully it will be fixed one day... !
  int idx = S1[0];
  if (len1 > 1) idx = (idx + S1[1]);
  idx &= 0x1f;

  void *newmem;
  newmem = realloc(m_english[idx], (m_numXlate[idx]+1)*sizeof(m_english[idx][0]));
  if (newmem == NULL)
  {
    free(S1); free(S2); return;
  };
  m_english[idx] = (ppCH)newmem;
  m_english[idx][m_numXlate[idx]] = NULL;
  newmem = realloc(m_language[idx], (m_numXlate[idx]+1)*sizeof(m_language[idx][0]));
  if (newmem == NULL)
  {
    free(S1); free(S2); return;
  };
  m_language[idx] = (ppCH)newmem;
  m_language[idx][m_numXlate[idx]] = NULL;
  m_numXlate[idx]++;
  int idx2 = m_numXlate[idx]-1;
  if (!experimental_overlay && (numLine < 182 || numLine > 213) && (numLine < 447 || numLine > 449)) {
      removeAccented(S2);
      SDL_strupr(S2);
  }
  m_english [idx][idx2] = S1;
  m_language[idx][idx2] = S2;
}

XTABL xlate;

// Whether a translation table was loaded: without one every lookup "misses" and the
// message below would spam English sessions, where the fallback text is already correct.
static bool translationLoaded = false;


struct AutoFree
{
  char *buf;
  int size;
  AutoFree(void){size=200000; buf = (char *)malloc(size);};
  ~AutoFree(void){free(buf);};
};

static bool readTranslationLine(char *buff, int size, FILE *f) {
    *buff = 0;
    if (!fgets(buff,size,f)) return false;
    int len = strlen(buff);
    while (len > 0 && (buff[len-1] == '\n' || buff[len-1] == '\r'))
	buff[--len] = 0;
    if (len >= 3 && !memcmp(buff, "\xEF\xBB\xBF", 3)) {
	memmove(buff, buff+3, len-2);
    }
    return true;
}

void ReadTranslationFile(char *tr)
{
  xlate.Clear();
  translationLoaded = false;
  if (!tr || !tr[0]) {
    translation[0] = 0;
    return;
  }
  if (tr != translation)
      strcpy(translation,tr);
  char path[FILENAME_MAX+17];
  char path2[FILENAME_MAX+17];
  snprintf(path,FILENAME_MAX+17,"%s/locale/orig.po",pwd);
  snprintf(path2,FILENAME_MAX+17,"%s/locale/%s",pwd,tr);
  FILE *f = fopen(path,"r");
  FILE *g = fopen(path2,"r");
  if (!f) {
      if (g) fclose(g);
      return;
  }
  if (!g) {
      if (f) fclose(f);
      return;
  }
  char buf[4096];
  char buf2[4096];
  int numLine = 0;
  while (readTranslationLine(buf,sizeof(buf),f))
  {
      if (!readTranslationLine(buf2,sizeof(buf2),g)) {
	  if (strcmp(translation, "zh-CN.po") != 0) break;
	  UI_MessageBox("2nd translation file too short","Warning", MESSAGE_OK);
	  fclose(f);
	  fclose(g);
	  return;
      }
      numLine++;
      size_t len = strlen(buf);
      if (len == 0) continue;
      if ( buf[0] == '#') continue;
      xlate.AddTranslation(buf,buf2,numLine);
  };
  translationLoaded = true;
  fclose(f);
  fclose(g);
}

const char *XTABL::Translate(const char *text)
{
    if (!text || !*text || (unsigned char)*text >= 0x80) return text;
    const char *start = text;
    while (*start == '\n') ++start;
    size_t exact = strlen(start);
    size_t length = exact;
    while (length && start[length-1] == ' ') --length;
    if (!length) return text;
    const int exact_bucket = (start[0] + start[1]) & 0x1f;
    const int trim_bucket = (start[0] + (length > 1 ? start[1] : 0)) & 0x1f;
    const char *result = NULL;
    for (int i=0; i<m_numXlate[exact_bucket]; ++i) {
        if (!strcmp(m_english[exact_bucket][i], start)) {
            result = m_language[exact_bucket][i];
            length = exact;
            break;
        }
    }
    if (!result && length != exact) {
        for (int i=0; i<m_numXlate[trim_bucket]; ++i) {
            const char *key = m_english[trim_bucket][i];
            if (strlen(key) == length && !memcmp(key, start, length)) {
                result = m_language[trim_bucket][i];
                break;
            }
        }
    }
    if (!result) return text;
    if (text == start && length == exact) return result;
    static char padded[4096];
    snprintf(padded, sizeof(padded), "%.*s%s%s", (int)(start-text), text, result, start+length);
    return padded;
}


const char *TranslateLanguage(const char *text)
{
  return xlate.Translate(text);
}

void XTABL::Visit(void (*visitor)(void *, const char *, const char *), void *context) const
{
  for (int bucket = 0; bucket < 32; ++bucket)
    for (int i = 0; i < m_numXlate[bucket]; ++i)
      if (strcmp(m_english[bucket][i], m_language[bucket][i]))
        visitor(context, m_english[bucket][i], m_language[bucket][i]);
}

void VisitTranslations(void (*visitor)(void *, const char *, const char *), void *context)
{
  xlate.Visit(visitor, context);
}

void TranslateWallLanguage(unsigned char *text)
{
  // character encoding -- A=0, B=1,... space=26;  period=27; end of line = 128; end of text=129
  int i;
  char *xText;
  for (i=0; text[i] != 129; i++)
  {
    if      (text[i] == 128) text[i] = '\n';
    else if (text[i] == 26)  text[i] = ' ';
    else if (text[i] == 27)  text[i] = '.';
    else                     text[i] = (char)('A' + text[i]);
  };
  text[i] = 0;
  xText = (char*)xlate.Translate((char *)text);
  const bool utf8 = experimental_overlay || ChineseLocalizationActive();
  if (!utf8) {
      // Reformat in 18 characters max the string, should have been done a very long time ago
      // will do differently with the experimental overlay
      int len=0,space=-1;
      for (size_t n=0; n<strlen(xText); n++) {
	  if (xText[n] == ' ') {
	      space = n;
	      len++;
	  } else if (xText[n] == 10)
	      len = 0;
	  else
	      len++;
	  if (len >= 18) {
	      if (space > -1) {
		  xText[space] = 10;
		  len = n-space;
		  space = -1;
	      }
	  }
      }
  }
  if (utf8) {
      if ((char*)text != xText)
	  strcpy((char*)text,xText);
      return;
  }

  for(i=0; xText[i] != 0; i++)
  {
    if ( (xText[i] >= 'A')  && (xText[i] <= 'Z') ) text[i] = (char)(xText[i] - 'A');
    else if (xText[i] == '\n') text[i] = 128;
    else if (xText[i] == '.')  text[i] = 27;
    else text[i] = 26;
  };
  text[i] = 129;
}

void CleanupTranslations(void)
{
  xlate.Clear();
}
