extends RefCounted
const Store=preload("res://online_accounts.gd")
static func cert_path() -> String:
	var configured:=OS.get_environment("BOF3_ONLINE_CERT")
	return configured if not configured.is_empty() else Store.directory().path_join("server.crt")
static func server_options() -> TLSOptions:
	var cert:=X509Certificate.new()
	var key:=CryptoKey.new()
	var path:=Store.directory().path_join("server.key")
	var cp:=cert_path()
	if FileAccess.file_exists(path) or FileAccess.file_exists(cp):
		if key.load(path)!=OK or cert.load(cp)!=OK: return null
	else:
		var crypto:=Crypto.new()
		key=crypto.generate_rsa(2048)
		if not key: return null
		cert=crypto.generate_self_signed_certificate(key,"CN=BOF3-ONLINE,O=BOF3 Local Server,C=US","20200101000000","20400101000000")
		if not cert or key.save(path)!=OK or cert.save(cp)!=OK: return null
	return TLSOptions.server(key,cert)
static func client_options() -> TLSOptions:
	var cert:=X509Certificate.new()
	# No trust-on-first-use over the network. The local server generates its
	# public certificate; remote deployments explicitly provision a trusted cert.
	if not FileAccess.file_exists(cert_path()) or cert.load(cert_path())!=OK: return null
	return TLSOptions.client(cert,"BOF3-ONLINE")
static func identity() -> String:
	var cert:=X509Certificate.new()
	if not FileAccess.file_exists(cert_path()) or cert.load(cert_path())!=OK: return ""
	return cert.save_to_string().sha256_text()
