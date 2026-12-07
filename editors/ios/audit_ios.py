#!/usr/bin/env python3
"""
Audit statique du projet iOS Rose (aucun Xcode requis).

Vérifie :
  1. project.pbxproj : syntaxe OpenStep, UUID dupliqués, références pendantes,
     cohérence des types (build files ⇄ file refs ⇄ phases ⇄ cible ⇄ projet),
     chemins de fichiers réels sur le disque.
  2. RoseApp.xcscheme : BlueprintIdentifier = une vraie cible du projet.
  3. Info.plist : clés requises, cohérence avec les réglages du pbxproj
     (bundle id, versions, cible de déploiement, familles d'appareils),
     icône déclarée présente sur le disque.
  4. Ressources web : fichiers cités par index.html présents, et
     rose-wasm-base64.js = bien rose.wasm encodé en base64 (md5).

Usage :
    python3 editors/ios/audit_ios.py

Sortie : rapport lisible ; code retour 0 si aucune erreur, 1 sinon.
Les AVERTISSEMENTS ne bloquent pas : ce sont des choses qu'Xcode injecte
lui-même au build (CFBundleSupportedPlatforms, DTPlatformName, ...).
"""
import base64
import hashlib
import os
import plistlib
import re
import sys
import xml.etree.ElementTree as ET

IOS_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.join(IOS_DIR, 'RoseApp.xcodeproj')
PBXPROJ = os.path.join(PROJECT_DIR, 'project.pbxproj')
SCHEME = os.path.join(PROJECT_DIR, 'xcshareddata', 'xcschemes', 'RoseApp.xcscheme')
APP_DIR = os.path.join(IOS_DIR, 'RoseApp')
INFO_PLIST = os.path.join(APP_DIR, 'Info.plist')
WEB_DIR = os.path.join(APP_DIR, 'web')

UUID_RE = re.compile(r'^[A-F0-9]{24}$')


# --------------------------------------------------------------------------
# Parseur OpenStep plist (le format de project.pbxproj)
# --------------------------------------------------------------------------
class OpenStepParser:
    def __init__(self, text):
        self.s = text
        self.i = 0

    def error(self, msg):
        ligne = self.s.count('\n', 0, self.i) + 1
        raise ValueError('%s (ligne %d)' % (msg, ligne))

    def skip_ws(self):
        s = self.s
        while self.i < len(s):
            c = s[self.i]
            if c in ' \t\r\n':
                self.i += 1
            elif s.startswith('/*', self.i):
                j = s.find('*/', self.i + 2)
                if j < 0:
                    self.error('commentaire /* non terminé')
                self.i = j + 2
            elif s.startswith('//', self.i):
                j = s.find('\n', self.i + 2)
                self.i = len(s) if j < 0 else j + 1
            else:
                break

    def parse(self):
        v = self.value()
        self.skip_ws()
        if self.i != len(self.s):
            self.error('texte inattendu après la valeur racine')
        return v

    def value(self):
        self.skip_ws()
        if self.i >= len(self.s):
            self.error('valeur attendue')
        c = self.s[self.i]
        if c == '{':
            return self.dict()
        if c == '(':
            return self.array()
        if c == '"':
            return self.string()
        return self.bare()

    def dict(self):
        self.i += 1  # {
        d = {}
        while True:
            self.skip_ws()
            if self.i >= len(self.s):
                self.error('dictionnaire non terminé')
            if self.s[self.i] == '}':
                self.i += 1
                return d
            k = self.value()
            if not isinstance(k, str):
                self.error('clé de dictionnaire non textuelle')
            self.skip_ws()
            if self.i >= len(self.s) or self.s[self.i] != '=':
                self.error('« = » attendu après la clé %r' % k)
            self.i += 1
            v = self.value()
            self.skip_ws()
            if self.i >= len(self.s) or self.s[self.i] != ';':
                self.error('« ; » attendu après la valeur de %r' % k)
            self.i += 1
            if k in d:
                self.error('clé %r dupliquée' % k)
            d[k] = v

    def array(self):
        self.i += 1  # (
        a = []
        while True:
            self.skip_ws()
            if self.i >= len(self.s):
                self.error('tableau non terminé')
            if self.s[self.i] == ')':
                self.i += 1
                return a
            a.append(self.value())
            self.skip_ws()
            if self.i < len(self.s) and self.s[self.i] == ',':
                self.i += 1

    def string(self):
        self.i += 1  # "
        out = []
        while self.i < len(self.s):
            c = self.s[self.i]
            if c == '"':
                self.i += 1
                return ''.join(out)
            if c == '\\':
                self.i += 1
                if self.i >= len(self.s):
                    self.error('échappement non terminé')
                e = self.s[self.i]
                out.append({'n': '\n', 't': '\t', 'r': '\r'}.get(e, e))
                self.i += 1
                continue
            out.append(c)
            self.i += 1
        self.error('chaîne non terminée')

    def bare(self):
        debut = self.i
        while self.i < len(self.s) and self.s[self.i] not in ' \t\r\n{}();,=':
            self.i += 1
        if self.i == debut:
            self.error('valeur nue vide')
        return self.s[debut:self.i]


# --------------------------------------------------------------------------
# Rapport
# --------------------------------------------------------------------------
class Rapport:
    def __init__(self):
        self.erreurs = []
        self.avertissements = []
        self.infos = []

    def erreur(self, msg):
        self.erreurs.append(msg)

    def avertir(self, msg):
        self.avertissements.append(msg)

    def info(self, msg):
        self.infos.append(msg)


def chemin_fichier_ref(uuid, objets, groupes_parents, racine_projet):
    """Résout le chemin disque d'une PBXFileReference sourceTree=<group>."""
    morceaux = []
    chemin = objets[uuid].get('path')
    if chemin:
        morceaux.append(chemin)
    courant = uuid
    while courant in groupes_parents:
        parent = groupes_parents[courant]
        chemin_groupe = objets[parent].get('path')
        if chemin_groupe:
            morceaux.append(chemin_groupe)
        courant = parent
    return os.path.join(racine_projet, *reversed(morceaux))


def parcourir_uuids(valeur, chemin, ids):
    """Relève les chaînes qui ressemblent à un UUID d'objet pbxproj."""
    if isinstance(valeur, dict):
        for k, v in valeur.items():
            parcourir_uuids(k, chemin + '.<clé>', ids)
            parcourir_uuids(v, chemin + '.' + k, ids)
    elif isinstance(valeur, list):
        for n, v in enumerate(valeur):
            parcourir_uuids(v, '%s[%d]' % (chemin, n), ids)
    elif isinstance(valeur, str) and UUID_RE.match(valeur):
        ids.append((valeur, chemin))


def audit_pbxproj(rap):
    with open(PBXPROJ, 'r', encoding='utf-8') as f:
        texte = f.read()
    try:
        racine = OpenStepParser(texte).parse()
    except ValueError as e:
        rap.erreur('project.pbxproj : %s' % e)
        return None
    if not isinstance(racine, dict) or 'objects' not in racine:
        rap.erreur('project.pbxproj : pas de dictionnaire « objects » à la racine')
        return None

    objets = racine['objects']
    rap.info('project.pbxproj : %d objets, format objectVersion=%s' %
             (len(objets), racine.get('objectVersion', '?')))

    # UUID dupliqués (le parseur les fusionnerait silencieusement : on
    # recompte les définitions dans le texte brut).
    definis = re.findall(r'^\t\t([A-F0-9]{24}) ', texte, re.M)
    vus = set()
    for u in definis:
        if u in vus:
            rap.erreur('UUID défini plusieurs fois : %s' % u)
        vus.add(u)

    # Références pendantes.
    ids = []
    parcourir_uuids(racine, 'racine', ids)
    for u, chemin in ids:
        if u not in objets:
            rap.erreur('référence pendante %s (%s)' % (u, chemin))

    # Objets inaccessibles depuis rootObject.
    if 'rootObject' not in racine or racine['rootObject'] not in objets:
        rap.erreur('rootObject absent ou référence un objet inconnu')
        return racine
    accessibles = set()
    a_voir = [racine['rootObject']]
    while a_voir:
        u = a_voir.pop()
        if u in accessibles or u not in objets:
            continue
        accessibles.add(u)
        sous_ids = []
        parcourir_uuids(objets[u], u, sous_ids)
        for su, _ in sous_ids:
            if su in objets and su not in accessibles:
                a_voir.append(su)
    for u in sorted(set(objets) - accessibles):
        rap.avertir('objet inatteignable depuis rootObject : %s (%s)' %
                    (u, objets[u].get('isa')))

    # Relations typées.
    exige = {
        'PBXBuildFile': [('fileRef', 'PBXFileReference')],
        'PBXGroup': [('children', None)],
        'PBXNativeTarget': [('buildConfigurationList', 'XCConfigurationList'),
                            ('buildPhases', None),
                            ('productReference', 'PBXFileReference')],
        'PBXProject': [('buildConfigurationList', 'XCConfigurationList'),
                       ('mainGroup', 'PBXGroup'),
                       ('productRefGroup', 'PBXGroup'),
                       ('targets', None)],
        'XCConfigurationList': [('buildConfigurations', None)],
    }
    for u, obj in objets.items():
        isa = obj.get('isa')
        if isa in exige:
            for champ, type_attendu in exige[isa]:
                if champ not in obj:
                    rap.erreur('%s %s : champ %r manquant' % (isa, u, champ))
                    continue
                val = obj[champ]
                refs = val if isinstance(val, list) else [val]
                for r in refs:
                    if r not in objets:
                        continue  # déjà signalé comme pendante
                    if type_attendu and objets[r].get('isa') != type_attendu:
                        rap.erreur('%s %s : %s → %s attendu, trouvé %s' %
                                   (isa, u, champ, type_attendu,
                                    objets[r].get('isa')))
        if isa and isa.endswith('BuildPhase') and 'files' in obj:
            for bf in obj['files']:
                if bf in objets and objets[bf].get('isa') != 'PBXBuildFile':
                    rap.erreur('%s %s : %s dans files n\'est pas un PBXBuildFile' %
                               (isa, u, bf))
                if isa == 'PBXResourcesBuildPhase' and bf in objets:
                    ref = objets[bf].get('fileRef')
                    if ref in objets and objets[ref].get('path') == 'Info.plist':
                        rap.erreur('Info.plist ne doit PAS être dans la phase Resources '
                                   '(Xcode refuse « Info.plist in Copy Bundle Resources »)')

    # Chemins réels des groupes et fichiers (sourceTree = <group>).
    groupes_parents = {}
    for u, obj in objets.items():
        if obj.get('isa') == 'PBXGroup':
            for enfant in obj.get('children', []):
                groupes_parents[enfant] = u
    verifies = 0
    for u, obj in objets.items():
        isa = obj.get('isa')
        if isa in ('PBXFileReference', 'PBXGroup') and obj.get('sourceTree') == '<group>':
            chemin = chemin_fichier_ref(u, objets, groupes_parents, IOS_DIR)
            if not os.path.exists(chemin):
                rap.erreur('%s %s : chemin introuvable %s' %
                           (isa, u, os.path.relpath(chemin, IOS_DIR)))
            else:
                verifies += 1
        elif isa == 'PBXFileReference' and obj.get('sourceTree') == 'BUILT_PRODUCTS_DIR':
            if obj.get('explicitFileType') != 'wrapper.application':
                rap.avertir('produit %s : type inattendu %s' %
                            (u, obj.get('explicitFileType')))
    rap.info('chemins vérifiés : %d existent sur disque' % verifies)

    # Réglages de build : une valeur par configuration de la cible.
    reglages = {}
    for u, obj in objets.items():
        if obj.get('isa') == 'XCBuildConfiguration':
            reglages.setdefault(obj.get('name'), {}).update(obj.get('buildSettings', {}))
    return racine, objets, reglages


def audit_scheme(rap, objets):
    if not os.path.exists(SCHEME):
        rap.erreur('schéma partagé absent : %s' % SCHEME)
        return
    try:
        arbre = ET.parse(SCHEME).getroot()
    except ET.ParseError as e:
        rap.erreur('RoseApp.xcscheme : XML invalide : %s' % e)
        return
    cibles = {u for u, o in objets.items() if o.get('isa') == 'PBXNativeTarget'}
    n = 0
    for ref in arbre.iter('BuildableReference'):
        ident = ref.get('BlueprintIdentifier')
        nom = ref.get('BlueprintName')
        if ident not in cibles:
            rap.erreur('schéma : BlueprintIdentifier %s (%s) n\'est pas une cible du projet' %
                       (ident, nom))
        else:
            n += 1
    if n == 0:
        rap.erreur('schéma : aucune BuildableReference vers une cible existante')
    rap.info('schéma : %d référence(s) de build vers une cible existante' % n)


def audit_info_plist(rap, objets, reglages):
    if not os.path.exists(INFO_PLIST):
        rap.erreur('Info.plist absent : %s' % INFO_PLIST)
        return None
    with open(INFO_PLIST, 'rb') as f:
        try:
            info = plistlib.load(f)
        except Exception as e:
            rap.erreur('Info.plist illisible : %s' % e)
            return None

    cles = ['CFBundleExecutable', 'CFBundleIdentifier', 'CFBundleName',
            'CFBundlePackageType', 'CFBundleShortVersionString', 'CFBundleVersion',
            'MinimumOSVersion', 'UIDeviceFamily', 'UIRequiredDeviceCapabilities',
            'UILaunchScreen', 'UIApplicationSceneManifest']
    for c in cles:
        if c not in info:
            rap.erreur('Info.plist : clé requise absente : %s' % c)

    # Réglages de la cible (toutes configurations : Release par défaut).
    conf = reglages.get('Release', {})
    attendus = [
        ('CFBundleIdentifier', 'PRODUCT_BUNDLE_IDENTIFIER'),
        ('CFBundleShortVersionString', 'MARKETING_VERSION'),
        ('CFBundleVersion', 'CURRENT_PROJECT_VERSION'),
        ('MinimumOSVersion', 'IPHONEOS_DEPLOYMENT_TARGET'),
    ]
    for cle_plist, reglage in attendus:
        if cle_plist in info and reglage in conf and str(info[cle_plist]) != str(conf[reglage]):
            rap.erreur('Info.plist : %s=%r ≠ %s=%r' %
                       (cle_plist, info[cle_plist], reglage, conf[reglage]))

    # CFBundleExecutable == PRODUCT_NAME=$(TARGET_NAME) == nom de la cible.
    noms_cibles = {o.get('name') for o in objets.values() if o.get('isa') == 'PBXNativeTarget'}
    if info.get('CFBundleExecutable') not in noms_cibles:
        rap.erreur('Info.plist : CFBundleExecutable=%r n\'est pas une cible (%s)' %
                   (info.get('CFBundleExecutable'), ', '.join(sorted(noms_cibles))))

    familles = [int(x) for x in str(conf.get('TARGETED_DEVICE_FAMILY', '')).split(',') if x.strip()]
    if familles and info.get('UIDeviceFamily') != familles:
        rap.erreur('Info.plist : UIDeviceFamily=%r ≠ TARGETED_DEVICE_FAMILY=%r' %
                   (info.get('UIDeviceFamily'), familles))

    if 'arm64' not in (info.get('UIRequiredDeviceCapabilities') or []):
        rap.erreur('Info.plist : UIRequiredDeviceCapabilities ne déclare pas arm64')

    # Icône : nom du catalogue déclaré par la cible, et fichier réel.
    nom_icone = conf.get('ASSETCATALOG_COMPILER_APPICON_NAME')
    catalogue = os.path.join(APP_DIR, 'Assets.xcassets', '%s.appiconset' % nom_icone)
    if not nom_icone:
        rap.erreur('pbxproj : ASSETCATALOG_COMPILER_APPICON_NAME absent')
    elif not os.path.isdir(catalogue):
        rap.erreur('icône : catalogue %s introuvable' % os.path.relpath(catalogue, IOS_DIR))
    else:
        with open(os.path.join(catalogue, 'Contents.json'), encoding='utf-8') as f:
            contenu = f.read()
        noms = re.findall(r'"filename"\s*:\s*"([^"]+)"', contenu)
        if not noms:
            rap.erreur('icône : Contents.json de %s ne référence aucun fichier' % nom_icone)
        for nom in noms:
            if not os.path.exists(os.path.join(catalogue, nom)):
                rap.erreur('icône : fichier %s absent du catalogue' % nom)

    if 'CFBundleSupportedPlatforms' not in info:
        rap.avertir('Info.plist : CFBundleSupportedPlatforms absent de la source '
                    '(normal : Xcode l\'injecte au build ; l\'IPA le porte)')
    if 'DTPlatformName' not in info:
        rap.avertir('Info.plist : DTPlatformName/DTPlatformVersion/DTSDKName absents '
                    '(injectés par Xcode au build)')

    # SwiftUI @main : UIApplicationMain n'est pas nécessaire.
    sources = [os.path.join(APP_DIR, n) for n in os.listdir(APP_DIR) if n.endswith('.swift')]
    main_swiftui = False
    for s in sources:
        with open(s, encoding='utf-8') as f:
            t = f.read()
        if re.search(r'@main\s+struct\s+\w+\s*:\s*App\b', t):
            main_swiftui = True
    if main_swiftui:
        rap.info('Info.plist : cycle de vie SwiftUI @main détecté → pas de clé UIApplicationMain requise')
    else:
        rap.avertir('Info.plist : aucun @main SwiftUI détecté ; vérifier UIApplicationMain')

    # API utilisées conditionnées par la cible de déploiement.
    cible = float(str(conf.get('IPHONEOS_DEPLOYMENT_TARGET', '0')).split('.')[0] or 0)
    api_min = {'scrollContentBackground': 16, 'NavigationStack': 16,
               'onChange(of:initial:)': 17, 'ContentUnavailableView': 17}
    for s in sources:
        with open(s, encoding='utf-8') as f:
            lignes = f.read().splitlines()
        for n, ligne in enumerate(lignes):
            nu = ligne.strip()
            if nu.startswith('//') or nu.startswith('*'):
                continue  # une mention en commentaire n'est pas un usage
            for api, mini in api_min.items():
                if api not in ligne or not cible or cible >= mini:
                    continue
                # Une garde #available/@available juste avant rend l'usage sûr.
                contexte = '\n'.join(lignes[max(0, n - 10):n + 1])
                if re.search(r'#?available\([^)]*iOS\s+%d' % mini, contexte):
                    continue
                rap.avertir('%s:%d utilise %s (iOS %d+) mais la cible est iOS %s '
                            '→ protéger par #available' %
                            (os.path.basename(s), n + 1, api, mini,
                             conf.get('IPHONEOS_DEPLOYMENT_TARGET')))
    return info


def audit_web(rap):
    index = os.path.join(WEB_DIR, 'index.html')
    if not os.path.exists(index):
        rap.erreur('web/index.html absent')
        return
    with open(index, encoding='utf-8') as f:
        html = f.read()
    for src in re.findall(r'<script[^>]+src="([^"]+)"', html):
        if not re.match(r'[a-z]+:', src) and not os.path.exists(os.path.join(WEB_DIR, src)):
            rap.erreur('index.html référence %s, absent de web/' % src)
    for nom in ('rose.wasm', 'rose-wasm.js', 'rose-wasm-base64.js'):
        if not os.path.exists(os.path.join(WEB_DIR, nom)):
            rap.erreur('web/%s absent' % nom)
    # La glue base64 doit encoder exactement rose.wasm.
    b64_path = os.path.join(WEB_DIR, 'rose-wasm-base64.js')
    wasm_path = os.path.join(WEB_DIR, 'rose.wasm')
    if os.path.exists(b64_path) and os.path.exists(wasm_path):
        with open(b64_path, encoding='utf-8') as f:
            t = f.read()
        m = re.search(r'ROSE_WASM_B64\s*=\s*"([A-Za-z0-9+/=\s]+)"', t)
        if not m:
            rap.erreur('rose-wasm-base64.js : ROSE_WASM_B64 introuvable')
        else:
            try:
                octets = base64.b64decode(re.sub(r'\s+', '', m.group(1)))
            except Exception as e:
                rap.erreur('rose-wasm-base64.js : base64 invalide (%s)' % e)
                return
            with open(wasm_path, 'rb') as f:
                wasm = f.read()
            if octets != wasm:
                rap.erreur('rose-wasm-base64.js ne correspond pas à rose.wasm '
                           '(%d o décodés ≠ %d o)' % (len(octets), len(wasm)))
            else:
                rap.info('web : base64 décodé = rose.wasm (%d o, md5 %s)' %
                         (len(wasm), hashlib.md5(wasm).hexdigest()))


def main():
    rap = Rapport()
    resultat = audit_pbxproj(rap)
    if resultat:
        _, objets, reglages = resultat
        audit_scheme(rap, objets)
        audit_info_plist(rap, objets, reglages)
    audit_web(rap)

    print('=== Audit du projet iOS Rose ===')
    for i in rap.infos:
        print('  ·', i)
    for a in rap.avertissements:
        print('  AVERTISSEMENT :', a)
    for e in rap.erreurs:
        print('  ERREUR :', e)
    print()
    if rap.erreurs:
        print('RÉSULTAT : ÉCHEC — %d erreur(s), %d avertissement(s)' %
              (len(rap.erreurs), len(rap.avertissements)))
        return 1
    print('RÉSULTAT : OK — 0 erreur, %d avertissement(s)' % len(rap.avertissements))
    return 0


if __name__ == '__main__':
    sys.exit(main())
