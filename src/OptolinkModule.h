#pragma once
#include "OpenKNX.h"
#include "knxprod.h"
#include <VitoWiFi.h>
//#include <OptolinkP300.hpp>
#include <functional>

// All implementations are now in OptolinkModule.cpp and the three address .cpp files


class OptolinkModule : public OpenKNX::Module
{
  private:
    // Three implementations for different heater types - Adressen_Abfrage
    void Adressen_Abfrage_200A();
    void Adressen_Abfrage_250A();
    void Adressen_Abfrage_300A();
    
    // Three implementations for different heater types - Adressen_Konfiguration_WW
    void Adressen_Konfiguration_WW_200A();
    void Adressen_Konfiguration_WW_250A();
    void Adressen_Konfiguration_WW_300A();
    
    // Three implementations for different heater types - Adressen_Konfiguration_Verdichter
    void Adressen_Konfiguration_Verdichter_200A();
    void Adressen_Konfiguration_Verdichter_250A();
    void Adressen_Konfiguration_Verdichter_300A();
    
    // Three implementations for different heater types - Schaltzeiten
    void Adressen_Schaltzeiten_HK1_200A();
    void Adressen_Schaltzeiten_HK1_250A();
    void Adressen_Schaltzeiten_HK1_300A();
    
    void Adressen_Schaltzeiten_HK2_200A();
    void Adressen_Schaltzeiten_HK2_250A();
    void Adressen_Schaltzeiten_HK2_300A();
    
    void Adressen_Schaltzeiten_HK3_200A();
    void Adressen_Schaltzeiten_HK3_250A();
    void Adressen_Schaltzeiten_HK3_300A();
    
    void Adressen_Schaltzeiten_WW_200A();
    void Adressen_Schaltzeiten_WW_250A();
    void Adressen_Schaltzeiten_WW_300A();
    
    void Adressen_Schaltzeiten_GR_200A();
    void Adressen_Schaltzeiten_GR_250A();
    void Adressen_Schaltzeiten_GR_300A();
    
    void VitoWiFi_onError();
    void VitoWifi_onResponse();
    //VitoWiFi::VitoWiFi<VitoWiFi::VS2> vitoWiFi{&SERIAL1};
    void CheckTimeoutInterval();
    void WartelisteAbarbeiten();




    void setupCustomFlash();
    void setupChannels();
    void setupFrontPlate();
    void setupVoltageMeasurement();
    void setupConstantCurrentMode();

  public:
    OptolinkModule();

    unsigned long int IntervalTimer[100] = {}; //millis letzter aufruf speichern
    uint16_t ParamTime[100] = {}; // jedweilige zeit des parameters
    uint8_t Warteliste[100] = {};  // aktuelle warteliste
    //OptolinkP300 _optolinkP300;
    struct Datapoint {
        uint16_t address;
        uint8_t length;
        uint8_t divider;
        uint16_t interval;
    };
    Datapoint Datapoints_Abfrage[100] = {};
    Datapoint Datapoints_Konfiguration_WW[100] = {};
    Datapoint Datapoints_Konfiguration_Verdichter[100] = {};
    Datapoint Datapoints_Schaltzeiten_HK1[100] = {};
    Datapoint Datapoints_Schaltzeiten_HK2[100] = {};
    Datapoint Datapoints_Schaltzeiten_HK3[100] = {};
    Datapoint Datapoints_Schaltzeiten_WW[100] = {};
    Datapoint Datapoints_Schaltzeiten_GR[100] = {};

    virtual void Adressen_Abfrage();
    virtual void Adressen_Konfiguration_WW();
    virtual void Adressen_Konfiguration_Verdichter();
    virtual void Adressen_Schaltzeiten_HK1();
    virtual void Adressen_Schaltzeiten_HK2();
    virtual void Adressen_Schaltzeiten_HK3();
    virtual void Adressen_Schaltzeiten_WW();
    virtual void Adressen_Schaltzeiten_GR();
    
      
    void loop(bool configured) override;
    void setup(bool configured) override;
#ifdef OPENKNX_DUALCORE
    void loop1(bool configured) override;
    void setup1(bool configured) override;
#endif
    const std::string name() override;
    const std::string version() override;
    void processInputKo(GroupObject &ko) override;
    bool processCommand(const std::string cmd, bool diagnoseKo);
    void showHelp() override;



};



extern OptolinkModule openknxOptolinkModule;


