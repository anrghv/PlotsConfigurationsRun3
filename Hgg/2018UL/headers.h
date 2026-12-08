// #ifndef HGG_BDT_HEADERS_H
// #define HGG_BDT_HEADERS_H

// #include <TMVA/RBDT.hxx>
// #include <vector>

// // Single-model evaluation.
// inline float eval_xgboost(
//     float Lepton_pt1,
//     float ptll,
//     float LowestQGLJet_pt1,
//     float LowestQGLJet_mass1,
//     float qgl_j1_lowestqgl,
//     float mjj,
//     float mjj_qgl,
//     float detajj,
//     float detajj_qgl,
//     float drjj,
//     float CleanJet_pt0,
//     float CleanJet_pt1
// ) {
//     // static: the model file is read from EOS only once per process
//     static TMVA::Experimental::RBDT bdt(
//         // "bdt_model",
//         "bdt_fold0",   // must equal the key used in SaveXGBoost
//         // "bdt_fold1",   // must equal the key used in SaveXGBoost
//         // "bdt_fold2",   // must equal the key used in SaveXGBoost
//         "/eos/user/a/araghav/xgboost_ml-hep/xgb_Hgg.root"
//     );

//     std::vector<float> inputs = {
//         Lepton_pt1,
//         ptll,
//         LowestQGLJet_pt1,
//         LowestQGLJet_mass1,
//         qgl_j1_lowestqgl,
//         mjj,
//         mjj_qgl,
//         detajj,
//         detajj_qgl,
//         drjj,
//         CleanJet_pt0,
//         CleanJet_pt1
//     };

//     return bdt.Compute(inputs)[0];
// }

// #endif



// NEW WAY TRAINING WITH FOLDS

#ifndef HGG_BDT_HEADERS_H
#define HGG_BDT_HEADERS_H

#include <TMVA/RBDT.hxx>
#include <memory>
#include <string>
#include <vector>

// Must match N_FOLDS in the training script.
constexpr unsigned int HGG_BDT_NFOLDS = 10;

inline float eval_xgboost(
    ULong64_t event,
    float Lepton_pt1,
    float ptll,
    float LowestQGLJet_pt1,
    float LowestQGLJet_mass1,
    float qgl_j1_lowestqgl,
    float mjj,
    float mjj_qgl,
    float detajj,
    float detajj_qgl,
    float drjj,
    float CleanJet_pt0,
    float CleanJet_pt1
) {
    // static: all fold models are read from EOS once per process
    static const std::vector<std::unique_ptr<TMVA::Experimental::RBDT>> bdts = [] {
        std::vector<std::unique_ptr<TMVA::Experimental::RBDT>> v;
        for (unsigned int k = 0; k < HGG_BDT_NFOLDS; ++k) {
            v.emplace_back(std::make_unique<TMVA::Experimental::RBDT>(
                "bdt_fold" + std::to_string(k),   // key used in SaveXGBoost
                "/eos/user/a/araghav/xgboost_ml-hep/xgb_Hgg.root"));
        }
        return v;
    }();

    std::vector<float> inputs = {
        Lepton_pt1, ptll, LowestQGLJet_pt1, LowestQGLJet_mass1,
        qgl_j1_lowestqgl, mjj, mjj_qgl, detajj, detajj_qgl, drjj,
        CleanJet_pt0, CleanJet_pt1
    };

    // same rule as training: fold = event % N_FOLDS
    return (*bdts[event % HGG_BDT_NFOLDS]).Compute(inputs)[0];
}

#endif