// src/main.cpp
#include "TDBParser.h"
#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <tdb-file>\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    TDBParser parser;
    parser.parse(infile);

    std::cout << "\n=== Elements ===\n";
    for (const auto& e : parser.getElements()) {
        std::cout << e.symbol << "\t" << e.ref_phase << "\t" << e.mass << "\t" << e.H298 << "\t" << e.S298 << "\n";
    }

    std::cout << "\n=== Species ===\n";
    for (const auto& s : parser.getSpecies()) {
        std::cout << s.name << "\t" << s.charge << "\t";
        for (const auto& el : s.composition) {
            std::cout << el.symbol << ":" << el.amount << " ";
        }
        std::cout << "\n";
    }

    std::cout << "\n=== Functions ===\n";
    for (const auto& f : parser.getFunctions()) {
      std::cout << f.name << ":\n";
      for (const auto& piece : f.expression_pieces) {
        std::cout << "  " << piece.expression << "  [T = " 
                  << piece.condition.T_min << " to " 
                  << piece.condition.T_max << ")\n";
      }
    }

    std::cout << "\n=== Phases ===\n";
    for (const auto& p : parser.getPhases()) {
        std::cout << p.name << "\t";
        for (auto val : p.site_ratios) std::cout << val << " ";
        std::cout << "\n";
        for (const auto& subl : p.constituents) {
            std::cout << "  Sublattice: ";
            for (const auto& sp : subl) std::cout << sp << " ";
            std::cout << "\n";
        }
    }

    std::cout << "\n=== Parameters ===\n";
    for (const auto& par : parser.getParameters()) {
        std::cout << par.type << "(" << par.phase << ",";
        for (size_t i = 0; i < par.constituents.size(); ++i) {
            for (size_t j = 0; j < par.constituents[i].size(); ++j) {
                std::cout << par.constituents[i][j];
                if (j < par.constituents[i].size() - 1) std::cout << ",";
            }
            if (i < par.constituents.size() - 1) std::cout << ":";
        }
        std::cout << ";" << par.order << ")\n";
        for (const auto& piece : par.expression_pieces) {
            std::cout << "  " << piece.expression << "  [T = " << piece.condition.T_min << " to " << piece.condition.T_max << ")\n";
        }
    }

    return 0;
}
