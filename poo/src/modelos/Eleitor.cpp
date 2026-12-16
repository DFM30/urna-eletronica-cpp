#include "modelos/Eleitor.h"

Eleitor::Eleitor(const std::string& idInterno, const std::string& nome,
                 const std::string& codigo, bool votou)
    : idInterno_(idInterno), nome_(nome), codigo_(codigo), votou_(votou) {}

const std::string& Eleitor::getIdInterno() const { return idInterno_; }
const std::string& Eleitor::getNome() const { return nome_; }
const std::string& Eleitor::getCodigo() const { return codigo_; }
bool Eleitor::jaVotou() const { return votou_; }
bool Eleitor::possuiCodigo() const { return !codigo_.empty(); }

void Eleitor::definirCodigo(const std::string& codigo) { codigo_ = codigo; }
void Eleitor::marcarComoVotou() { votou_ = true; }
