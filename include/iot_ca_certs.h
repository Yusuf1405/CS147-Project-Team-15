#pragma once
// Root CA certificates for TLS server verification (Lab 6).
//
// EMQX Serverless CA bundle: DigiCert Global Root G2 and DigiCert Global Root CA.
// Confirm the CA chain for YOUR deployment using the EMQX Cloud Overview download.
// Bundle contains public DigiCert trust anchors. Check against the CA certificate
// downloaded from your EMQX Cloud deployment Overview, and replace if needed.
// CA certificates are public and safe to commit. Private keys must stay private.
static const char EMQX_CA_BUNDLE_PEM[] =
"-----BEGIN CERTIFICATE-----\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"MrY=\n"
"-----END CERTIFICATE-----\n";
