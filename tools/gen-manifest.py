import sys, os, json
from pbxproj import XcodeProject
repo=sys.argv[1]
p=XcodeProject.load(f'{repo}/{repo}.xcodeproj/project.pbxproj')
o=p.objects
# parent map for path resolution
parent={}
for k,v in o.get_objects_in_section('PBXGroup').__iter__() if False else []: pass
groups={g.get_id():g for g in o.get_objects_in_section('PBXGroup')}
for g in groups.values():
    for c in (g.children or []): parent[c]=g.get_id()
def full(ref):
    parts=[]; cur=ref
    while cur:
        n=o[cur]
        pth=getattr(n,'path',None) or getattr(n,'name',None)
        st=getattr(n,'sourceTree','<group>')
        if pth: parts.append(pth)
        if st=='SOURCE_ROOT' or st=='<absolute>': break
        cur=parent.get(cur)
    return os.path.normpath('/'.join(reversed(parts)))
out={}
for t in o.get_objects_in_section('PBXNativeTarget'):
    srcs=[];hdrs=[]
    for ph in t.buildPhases:
        n=o[ph]
        if n.isa=='PBXSourcesBuildPhase':
            for f in n.files:
                bf=o[f]
                if getattr(bf,'fileRef',None): srcs.append(full(bf.fileRef))
    out[t.name]={'type':t.productType,'product':getattr(t,'productName',t.name),'src':srcs}
json.dump(out,open(f'{repo}.targets.json','w'),indent=1)
print(repo,len(out))
for t in o.get_objects_in_section('PBXNativeTarget'):
    cl=o[t.buildConfigurationList]
    for c in cl.buildConfigurations:
        b=o[c]
        if b.name=='Release':
            s={k:(v if isinstance(v,(str,list)) else str(v)) for k,v in ((k,getattr(b.buildSettings,k)) for k in b.buildSettings.get_keys())}
            out[t.name]['settings']=s
            xc=getattr(b,'baseConfigurationReference',None)
            if xc: out[t.name]['xcconfig']=full(xc)
json.dump(out,open(f'{repo}.targets.json','w'),indent=1)
# project-level + libs
proj=[x for x in o.get_objects_in_section('PBXProject')][0]
pset={}
for c in o[proj.buildConfigurationList].buildConfigurations:
    b=o[c]
    if b.name=='Release':
        pset={k:getattr(b.buildSettings,k) for k in b.buildSettings.get_keys()}
        pset={k:(v if isinstance(v,(str,list)) else str(v)) for k,v in pset.items()}
for t in o.get_objects_in_section('PBXNativeTarget'):
    libs=[]
    for ph in t.buildPhases:
        n=o[ph]
        if n.isa=='PBXFrameworksBuildPhase':
            for f in n.files:
                bf=o[f]
                if getattr(bf,'fileRef',None): libs.append(full(bf.fileRef))
    out[t.name]['libs']=libs
    out[t.name]['deps']=[o[o[d].target].name for d in (t.dependencies or []) if getattr(o[d],'target',None)]
out['__project__']={'settings':pset}
json.dump(out,open(f'{repo}.targets.json','w'),indent=1)
