from setuptools import Extension, setup

setup(ext_modules=[
    Extension("proboj_mapgen._paths", ["proboj_mapgen/_paths.c"], optional=True),
])
