class Main {
    main() : Object {
        {
            (new TestAll).test_keywords();
            (new TestAll).test_strings();
            (new TestAll).test_comments();
        }
    };
};

class TestAll inherits IO {
    
    (* 测试所有关键字 *)
    test_keywords() : SELF_TYPE {
        {
            out_string("Testing keywords...\n");
            
            if true then
                out_string("If branch executed\n")
            else
                out_string("Else branch executed\n")
            fi;
            
            out_string("Testing while loop...\n");
            while false loop
                out_string("This should not print\n")
            pool;
            
            out_string("Testing let binding...\n");
            let x : Int <- 0 in {
                out_string("Let binding works: ").out_int(x).out_string("\n");
                
                out_string("Testing case statement...\n");
                case x of
                    y : Int => {
                        out_string("Case matched: ").out_int(y).out_string("\n");
                        new SELF_TYPE;
                    };
                esac;
            };
            
            out_string("Testing isvoid and not...\n");
            if not isvoid self then
                out_string("Self is not void\n")
            else
                out_string("Self is void\n")
            fi;
            
            self;
        }
    };
    
    (* 测试字符串和转义 *)
    test_strings() : String {
        {
            out_string("Testing strings and escapes...\n");
            out_string("String: Hello\\nWorld\\t\\\"Quote\\\"\\\\Backslash\n");
            "Hello\nWorld\t\"Quote\"\\Backslash";
        }
    };
    
    (* 测试注释 *)
    test_comments() : Int {
        {
            out_string("Testing comments...\n");
            (* 单行注释 *)
            (* 多行
               注释 *)
            (* 嵌套 (* 注释 *) 测试 *)
            out_string("Comments parsed successfully\n");
            42;
        }
    };
};
