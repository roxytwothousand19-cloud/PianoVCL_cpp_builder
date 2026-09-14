#ifndef WebBridgeH
#define WebBridgeH

#include <System.hpp>
#include <ComObj.hpp>
#include <ActiveX.hpp>

class ScopeBridge : public TAutoObject
{
public:
    __fastcall ScopeBridge();
    virtual __fastcall ~ScopeBridge();

	// Hier komen later je methodes/properties
	UnicodeString getPathData();

    // Automatisch geexponeerd naar COM
//    virtual void __fastcall InitializeObject();
};

#endif
