#ifndef ROOT_Ex03RootManager
#define ROOT_Ex03RootManager

//------------------------------------------------
// The Geant4 Virtual Monte Carlo package
// Copyright (C) 2013 - 2018 Ivana Hrivnacova
// All rights reserved.
//
// For the licensing terms see geant4_vmc/LICENSE.
// Contact: root-vmc@cern.ch
//-------------------------------------------------

/// \file Ex03RootManager.h
/// \brief Definition of the Ex03RootManager class
///
/// \author I. Hrivnacova; IPN Orsay

#include "TMCtls.h"
#include <Rtypes.h>

class TParticle;
class TFile;
class TTree;

/// \brief The Root IO manager for VMC examples for both sequential and
/// multi-threaded applications.
///
/// It facilitates use of ROOT IO in VMC examples and also handles necessary
/// locking in multi-threaded applications.

class Ex03RootManager {
public:
   /// Root file mode
   enum FileMode {
      kRead, // Read mode
      kWrite // Write mode
   };

public:
   // static access method
   static Ex03RootManager *Instance();

   // static method for activating debug mode
   static void SetDebug(Bool_t debug);
   static Bool_t GetDebug();

   Ex03RootManager(const char *projectName, FileMode fileMode = kWrite, Int_t threadRank = -1);
   virtual ~Ex03RootManager();

   // methods
   void Register(const char *name, const char *className, void *objAddress);
   void Register(const char *name, const char *className, const void *objAddress);
   void Fill();
   void WriteAll();
   void Close();
   void WriteAndClose();
   void ReadEvent(Int_t i);

private:
   // not implemented
   Ex03RootManager(const Ex03RootManager &rhs);
   Ex03RootManager &operator=(const Ex03RootManager &rhs);

   // global static data members
   static Int_t fgCounter; // The counter of instances
   // static data members
   static Bool_t fgDebug; // Option to activate debug printings

#if !defined(__CINT__)
   static TMCThreadLocal Ex03RootManager *fgInstance; // singleton instance
#else
   static Ex03RootManager *fgInstance; // singleton instance
#endif

   // Methods
   void OpenFile(const char *projectName, FileMode fileMode, Int_t threadRank);

   // data members
   Int_t fId;        // This manager ID
   TFile *fFile;     // Root output file
   TTree *fTree;     // Root output tree
   Bool_t fIsClosed; // Info whether its file was closed
};

// inline functions

inline void Ex03RootManager::SetDebug(Bool_t debug)
{
   fgDebug = debug;
}

inline Bool_t Ex03RootManager::GetDebug()
{
   return fgDebug;
}

#endif // ROOT_Ex03RootManager
