@echo off
cpplint --recursive --root src\EnigmaSim.Core src\EnigmaSim.Core
cpplint --recursive --root src\EnigmaSim.Demo src\EnigmaSim.Demo
cpplint --recursive --root src\EnigmaSim.Web src\EnigmaSim.Web
