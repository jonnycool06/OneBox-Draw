#ifndef aircraftTypes_h
#define aircraftTypes_h

    enum AIRCRAFTTYPES{
        AIRCRAFT_A320,
        AIRCRAFT_A330,
        AIRCRAFT_A350,
        AIRCRAFT_A380,
        AIRCRAFT_B787,
        AIRCRAFT_B777,
        AIRCRAFT_B747
    };

    enum A320VARIANTS{
        FBW_A32NX,
        FNX_A320CEO,
        HORLVFR_A320NEO
    };

    enum A330VARIANTS{
        HDW_A330X
    };

    enum A380VARIANTS{
        FBW_A380X
    };

    enum A350VARIANTS {
        INI_A350
    };

    enum B787VARIANTS {
        HOR_B789,
        ASO_B78X,
        KUR_B788
    };

    enum AIRCRAFTSELECTORDRAWLEVEL{
        DRAWTYPE,
        DRAWVARIANT,
        DRAWVERSION
    };

#endif