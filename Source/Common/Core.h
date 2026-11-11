/*  Copyright (c) MediaArea.net SARL. All Rights Reserved.
 *
 *  Use of this source code is governed by a BSD-style license that can
 *  be found in the License.html file in the root of the source tree.
 */

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// Core functions
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//---------------------------------------------------------------------------
#ifndef CoreH
#define CoreH
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//CLI without Unicode (MEDIAINFO_CLI_NOUNICODE, not for Windows): narrow strings, the arguments as the system gives them and the output in
//the encoding of the locale, with the classes of the library for these strings (or its C API), so whatever the Unicode mode of the library
//and without ZenLib
#if defined(MEDIAINFO_CLI_NOUNICODE)
    #if defined(_WIN32)
        #error MEDIAINFO_CLI_NOUNICODE is not for Windows
    #endif
    #undef UNICODE //Also if it comes from the flags of the libraries
    #undef _UNICODE
#endif

//---------------------------------------------------------------------------
#ifdef MEDIAINFO_DLL_RUNTIME
    #include "MediaInfoDLL/MediaInfoDLL.h"
    #define MediaInfoNameSpace MediaInfoDLL
#elif defined MEDIAINFO_DLL_STATIC
    #include "MediaInfoDLL/MediaInfoDLL_Static.h"
    #define MediaInfoNameSpace MediaInfoDLL
#else
    #include "MediaInfo/MediaInfoList.h"
    #define MediaInfoNameSpace MediaInfoLib
#endif
#include <vector>
using namespace MediaInfoNameSpace;

//---------------------------------------------------------------------------
//Classes of the library
#if defined(MEDIAINFO_CLI_NOUNICODE) && !defined(MEDIAINFO_DLL_RUNTIME) && !defined(MEDIAINFO_DLL_STATIC)
    typedef MediaInfoLib::MediaInfoA Core_MediaInfo;
    typedef MediaInfoLib::MediaInfoListA Core_MediaInfoList;
#else
    typedef MediaInfoNameSpace::MediaInfo Core_MediaInfo;
    typedef MediaInfoNameSpace::MediaInfoList Core_MediaInfoList;
#endif
//---------------------------------------------------------------------------

//***************************************************************************
// Class Core
//***************************************************************************

class Core
{
public:
    //Constructor/Destructor
    Core();
    ~Core();

    //Menu
    size_t  Menu_File_Open_File             (const MediaInfoNameSpace::String &FileName);
    void    Menu_File_Open_Files_Begin      (bool Close=true, bool WithThread=false);
    size_t  Menu_File_Open_Files_Continue   (const MediaInfoNameSpace::String &FileName);
    void    Menu_File_Open_Directory        (const MediaInfoNameSpace::String &DirectoryName);
    void    Menu_View_Easy                  ();
    void    Menu_View_Sheet                 ();
    void    Menu_View_Tree                  ();
    void    Menu_View_Text                  ();
    void    Menu_View_HTML                  ();
    void    Menu_View_CSV                   ();
    void    Menu_View_Graph_Svg             ();
    void    Menu_View_OutputFormat          (const MediaInfoNameSpace::String &Name); //Any output format of OutputFormats_Get()
    void    Menu_Option_Preferences_Inform  (const MediaInfoNameSpace::String &Inform);
    MediaInfoNameSpace::String  Menu_Option_Preferences_Option  (const MediaInfoNameSpace::String &Param, const MediaInfoNameSpace::String &Value);
    void    Menu_Debug_Complete             (bool Value);
    void    Menu_Debug_Details              (float Value);
    void    Menu_Debug_Demux                (const MediaInfoNameSpace::String &Value);
    void    Menu_Help_Version               ();
    void    Menu_Help_Info_Formats          ();
    void    Menu_Help_Info_Codecs           ();
    void    Menu_Help_Info_Parameters       ();
    void    Menu_Help_Info_CanHandleUrls    ();
    void    Menu_Language                   (const MediaInfoNameSpace::String &Language);

    //Datas
    MediaInfoNameSpace::String &Inform_Get();
    enum kind {Kind_Easy, Kind_Sheet, Kind_Tree, Kind_HTML, Kind_Text, Kind_CSV, Kind_Graph_Svg, Kind_OutputFormat};
    kind    Kind_Get();

    //Output formats provided by MediaInfoLib (Info_OutputFormats)
    struct output_format
    {
        MediaInfoNameSpace::String Name; //Value of the Inform option
        MediaInfoNameSpace::String Description;
        MediaInfoNameSpace::String MimeType;
        bool IsXml() const;
        bool IsJson() const;
        MediaInfoNameSpace::String Extension() const; //Without dot
    };
    static const std::vector<output_format>& OutputFormats_Get();
    MediaInfoNameSpace::String  Inform_Get          (size_t Pos, stream_t StreamKind, size_t StreamPos);

    //Accessors to MI
    size_t Count_Get();
    size_t Count_Get (size_t FilePos, stream_t StreamKind, size_t StreamNumber=(size_t)-1);
    MediaInfoNameSpace::String Get (size_t FilePos, stream_t StreamKind, size_t StreamNumber, size_t Parameter, info_t InfoKind=Info_Text);
    MediaInfoNameSpace::String Get (size_t FilePos, stream_t StreamKind, size_t StreamNumber, const MediaInfoNameSpace::String &Parameter, info_t InfoKind=Info_Text);
    MediaInfoNameSpace::String Summary_Get(int File_Pos, stream_t StreamKind, size_t StreamPos);
    MediaInfoNameSpace::String Parameters();
    MediaInfoNameSpace::String StreamName (stream_t StreamKind);
    size_t State_Get();
    static MediaInfoNameSpace::String FormatCount(const MediaInfoNameSpace::String& Message, size_t Count,
        stream_t Kind=Stream_General, const MediaInfoNameSpace::String& Formats=MediaInfoNameSpace::String());

    //Temp
    void    Data_Prepare();
    MediaInfoNameSpace::String &Text_Get() {return Text;};
    void* GUI_Main_Handler;

    Core_MediaInfoList* MI;
protected:
    MediaInfoNameSpace::String  Text;
    kind    Kind;
    float   Details;
    MediaInfoNameSpace::String  Demux;

private:
    Core (const Core&);
	Core &operator =(const Core &a);

    friend class GUI_Main_Common_Core;
    friend class GUI_Main_Easy_Core;
    friend class GUI_Main_Easy_Box_Core;
};

#endif
